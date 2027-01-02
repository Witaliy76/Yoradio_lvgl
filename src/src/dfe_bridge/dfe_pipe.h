// Byte pipe between one web page and the DFE module. No Arduino here: also built and tested on a PC.
// Труба байтов между одной веб-страницей и модулем DFE. Без Arduino: собирается и на ПК.
#pragma once
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <mutex>

namespace dfe_bridge {

// The wire to the module. Every wait has a limit. / Провод к модулю. Любое ожидание с пределом.
struct DfeLink {
  virtual bool begin() = 0;
  virtual size_t read(uint8_t* to, size_t max, uint32_t wait_ms) = 0;
  virtual size_t write(const uint8_t* from, size_t len, uint32_t wait_ms) = 0;
  virtual void reset() = 0;  // forget unread bytes / забыть недочитанное
  virtual ~DfeLink() = default;
};

// Fixed ring over memory given by the caller. / Кольцо поверх чужой памяти.
class Ring {
 public:
  void attach(uint8_t* memory, size_t size) { mem_ = memory; size_ = size; clear(); }
  void clear() { head_ = used_ = 0; }
  size_t used() const { return used_; }

  bool push(const uint8_t* data, size_t len) {
    if (len > size_ - used_) return false;
    const size_t at = (head_ + used_) % size_;
    const size_t first = len < size_ - at ? len : size_ - at;
    memcpy(mem_ + at, data, first);
    memcpy(mem_, data + first, len - first);
    used_ += len;
    return true;
  }

  size_t pop(uint8_t* to, size_t max) {
    const size_t len = max < used_ ? max : used_;
    const size_t first = len < size_ - head_ ? len : size_ - head_;
    memcpy(to, mem_ + head_, first);
    memcpy(to + first, mem_, len - first);
    head_ = (head_ + len) % size_;
    used_ -= len;
    return len;
  }

 private:
  uint8_t* mem_ = nullptr;
  size_t size_ = 0, head_ = 0, used_ = 0;
};

struct Counters {
  uint32_t from_page = 0, to_page = 0;  // bytes / байты
  uint32_t overflows = 0, sessions = 0, refused = 0;
};

// Called from three tasks: network (claim, from_page, release), bridge (step), web loop (take_for_page).
// Вызывается из трёх задач: сеть, мост, цикл веб-сервера.
class Pipe {
 public:
  static constexpr uint32_t BATCH_MS = 25;
  static constexpr size_t BATCH_BYTES = 1024;
  static constexpr uint32_t SILENT_PAGE_MS = 15000;

  void attach(uint8_t* to_module, size_t to_size, uint8_t* to_page, size_t page_size) {
    to_module_.attach(to_module, to_size);
    to_page_.attach(to_page, page_size);
  }

  // One page at a time; `client` is never 0. / Одна страница за раз.
  bool claim(uint32_t client, uint32_t now) {
    Lock lock(mutex_);
    if (client_ || suspended_) {
      counters_.refused++;
      return false;
    }
    client_ = client;
    heard_ = now;
    counters_.sessions++;
    restart();
    return true;
  }

  uint32_t client() const {
    Lock lock(mutex_);
    return client_;
  }

  void release(uint32_t client) {
    Lock lock(mutex_);
    if (client_ == client) drop();
  }

  void from_page(uint32_t client, const uint8_t* data, size_t len, uint32_t now) {
    Lock lock(mutex_);
    if (client_ != client || broken_) return;
    heard_ = now;
    counters_.from_page += len;
    if (!to_module_.push(data, len)) overflow();
  }

  // The client to disconnect, or 0. Its place is free right away. / Кого отключить, или 0.
  uint32_t take_failed(uint32_t now) {
    Lock lock(mutex_);
    // Signed: another task may have just set heard_ later than our `now`.
    // Со знаком: другая задача могла записать heard_ позже нашего now.
    const bool silent = int32_t(now - heard_) > int32_t(SILENT_PAGE_MS);
    if (!client_ || !(broken_ || suspended_ || silent)) return 0;
    const uint32_t client = client_;
    drop();
    return client;
  }

  // Bytes for the page when a batch is due. / Байты для страницы, когда пора отправлять.
  size_t take_for_page(uint8_t* to, size_t max, uint32_t now) {
    Lock lock(mutex_);
    if (!client_ || broken_ || !to_page_.used()) return 0;
    if (to_page_.used() < BATCH_BYTES && now - sent_ < BATCH_MS) return 0;
    sent_ = now;
    const size_t len = to_page_.pop(to, max);
    counters_.to_page += len;
    return len;
  }

  // One turn of the bridge task. false: nothing moved, the task may rest.
  // Один шаг задачи моста. false: байтов не было, можно отдохнуть.
  bool step(DfeLink& link, uint32_t wait_ms) {
    uint8_t chunk[256];
    uint32_t session;
    size_t len;
    {
      Lock lock(mutex_);
      if (!client_ || suspended_) return false;
      session = session_;
      len = to_module_.pop(chunk, sizeof(chunk));
    }
    if (session != seen_session_) {
      link.reset();
      seen_session_ = session;
    }
    const bool lost = len && link.write(chunk, len, 50) != len;
    const size_t got = link.read(chunk, sizeof(chunk), len ? 0 : wait_ms);
    Lock lock(mutex_);
    if (session != session_ || broken_) return true;  // bytes of a closed page / байты закрытой страницы
    if (lost || (got && !to_page_.push(chunk, got))) overflow();
    return len || got;
  }

  void suspend(bool on) {
    Lock lock(mutex_);
    suspended_ = on;
  }

  Counters counters() const {
    Lock lock(mutex_);
    return counters_;
  }

 private:
  using Lock = std::lock_guard<std::mutex>;

  void restart() {
    to_module_.clear();
    to_page_.clear();
    broken_ = false;
    session_++;
  }
  void drop() {
    client_ = 0;
    restart();
  }
  // A stream with a hole is useless: disconnect, the page reads everything again.
  // Поток с дырой бесполезен: отключить, страница перечитает всё заново.
  void overflow() {
    broken_ = true;
    counters_.overflows++;
  }

  mutable std::mutex mutex_;
  Ring to_module_, to_page_;
  Counters counters_;
  uint32_t client_ = 0, session_ = 0, heard_ = 0, sent_ = 0;
  uint32_t seen_session_ = 0;  // bridge task only / только задача моста
  bool broken_ = false, suspended_ = false;
};

inline bool is_local_host(const char* host) {
  size_t len = strcspn(host, ":");
  if (len > 6 && strncmp(host + len - 6, ".local", 6) == 0) return true;
  size_t digits = 0, dots = 0;
  for (size_t i = 0; i < len; i++) {
    if (host[i] >= '0' && host[i] <= '9') digits++;
    else if (host[i] == '.') dots++;
    else return false;
  }
  return digits >= 4 && dots == 3;
}

// Only a page of this radio, opened by address or by name.local, may connect.
// Подключиться может только страница этого радио, открытая по адресу или name.local.
inline bool origin_allowed(const char* origin, const char* host) {
  static const char scheme[] = "http://";
  return is_local_host(host) && strncmp(origin, scheme, 7) == 0 && strcmp(origin + 7, host) == 0;
}

}  // namespace dfe_bridge
