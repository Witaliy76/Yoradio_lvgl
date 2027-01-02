// g++ -std=c++17 -fsanitize=thread -pthread pipe_test.cpp -o pipe_test && ./pipe_test
#include <algorithm>
#include <atomic>
#include <cassert>
#include <cstdio>
#include <random>
#include <thread>
#include <vector>
#include "../dfe_pipe.h"
using namespace dfe_bridge;
#define CHECK(x) do { if (!(x)) { printf("FAILED line %d: %s\n", __LINE__, #x); return 1; } } while (0)

struct Echo : DfeLink {
  std::vector<uint8_t> bytes;
  int resets = 0;
  bool deaf = false;
  bool begin() override { return true; }
  size_t read(uint8_t* to, size_t max, uint32_t) override {
    const size_t n = std::min(max, bytes.size());
    std::copy_n(bytes.begin(), n, to);
    bytes.erase(bytes.begin(), bytes.begin() + n);
    return n;
  }
  size_t write(const uint8_t* from, size_t len, uint32_t) override {
    if (deaf) return 0;
    bytes.insert(bytes.end(), from, from + len);
    return len;
  }
  void reset() override { bytes.clear(); resets++; }
};

int main() {
  std::vector<uint8_t> a(4096), b(16384), out(1024);
  Pipe pipe;
  pipe.attach(a.data(), a.size(), b.data(), b.size());
  Echo link;
  const uint8_t hi[] = {1, 2, 3};

  // one page, the second is refused
  CHECK(pipe.claim(7, 0) && !pipe.claim(8, 0));
  pipe.from_page(8, hi, 3, 0);
  CHECK(!pipe.step(link, 0) && link.resets == 1);
  // batch: nothing before 25 ms, then all
  pipe.from_page(7, hi, 3, 0);
  CHECK(pipe.step(link, 0));
  CHECK(pipe.take_for_page(out.data(), 1024, 10) == 0);
  CHECK(pipe.take_for_page(out.data(), 1024, 30) == 3 && out[2] == 3);
  // old commands and old answers do not reach the next page
  pipe.from_page(7, hi, 3, 0);
  pipe.release(7);
  CHECK(pipe.claim(9, 0));
  CHECK(!pipe.step(link, 0) && link.resets == 2 && pipe.take_for_page(out.data(), 1024, 100) == 0);
  pipe.release(7);  // a late goodbye of the old page changes nothing
  CHECK(pipe.client() == 9);
  // overflow towards the module
  for (int i = 0; i < 5; i++) pipe.from_page(9, out.data(), 1024, 0);
  CHECK(pipe.take_failed(1) == 9 && pipe.client() == 0 && pipe.counters().overflows == 1);
  // overflow towards the page
  CHECK(pipe.claim(10, 0));
  for (int i = 0; i < 20; i++) { pipe.from_page(10, out.data(), 1024, 0); for (int k = 0; k < 4; k++) pipe.step(link, 0); }
  CHECK(pipe.take_failed(1) == 10);
  // the wire does not take bytes
  CHECK(pipe.claim(11, 0));
  link.deaf = true;
  pipe.from_page(11, hi, 3, 0);
  pipe.step(link, 0);
  CHECK(pipe.take_failed(1) == 11);
  link.deaf = false;
  // a sleeping phone frees its place
  CHECK(pipe.claim(12, 0) && pipe.take_failed(15000) == 0 && pipe.take_failed(15001) == 12);
  // a byte that came a moment after the clock was read is not silence
  CHECK(pipe.claim(15, 100) && pipe.take_failed(99) == 0);
  pipe.release(15);
  // firmware update
  CHECK(pipe.claim(13, 0));
  pipe.suspend(true);
  CHECK(pipe.take_failed(1) == 13 && !pipe.claim(14, 0));
  pipe.suspend(false);
  CHECK(pipe.claim(14, 0));
  pipe.release(14);

  // where the page may come from
  CHECK(origin_allowed("http://192.168.1.5", "192.168.1.5") && origin_allowed("http://radio.local", "radio.local"));
  CHECK(!origin_allowed("http://evil.com", "192.168.1.5") && !origin_allowed("http://evil.com", "evil.com"));
  CHECK(!origin_allowed("", "192.168.1.5") && !origin_allowed("null", "192.168.1.5") && !origin_allowed("http://192.168.1.50", "192.168.1.5"));

  // three threads: every byte comes back in order
  CHECK(pipe.claim(20, 0));
  std::atomic<bool> stop{false};
  std::thread bridge([&] { while (!stop) if (!pipe.step(link, 0)) std::this_thread::yield(); });
  const size_t total = 2000000;
  std::atomic<size_t> got{0};
  std::thread network([&] {
    std::mt19937 random(1);
    for (size_t sent = 0; sent < total;) {
      if (sent - got > 2000) { std::this_thread::yield(); continue; }
      uint8_t part[600];
      const size_t n = std::min<size_t>(random() % 600 + 1, total - sent);
      for (size_t i = 0; i < n; i++) part[i] = uint8_t((sent + i) * 31 >> 3);
      pipe.from_page(20, part, n, 0);
      sent += n;
    }
  });
  bool right = true;
  for (uint32_t now = 0; got < total && pipe.client() && !pipe.take_failed(0); now += 30) {
    const size_t n = pipe.take_for_page(out.data(), 1024, now);
    for (size_t i = 0; i < n; i++) right &= out[i] == uint8_t((got + i) * 31 >> 3);
    got += n;
  }
  network.join();
  stop = true;
  bridge.join();
  CHECK(right && got == total);
  puts("ok");
}
