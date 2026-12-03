#include "../include/logger_console.hpp"
#include <array>
#include <cstdlib>
#include <fmt/base.h>
#include <fmt/core.h>
#include <fmt/format.h>
#include <fmt/std.h>
#include <random>
#include <thread>
#include <vector>

logalter::LogLevel random_level() {
  static constexpr std::array<logalter::LogLevel, 5> tmp = {
      logalter::LogLevel::DEBUG, logalter::LogLevel::INFO,
      logalter::LogLevel::WARNING, logalter::LogLevel::ERROR,
      logalter::LogLevel::CRITICAL};

  thread_local std::mt19937 gen{std::random_device{}()};
  std::uniform_int_distribution<std::size_t> dist(0, tmp.size() - 1);

  return tmp[dist(gen)];
};

int main() {
  std::vector<std::thread> workers;
  logalter::LoggerConsole log;

  for (int i = 0; i < 20; ++i) {
    workers.emplace_back([&log]() {
      log.log(fmt::format("Test message from worker {}",
                          std::this_thread::get_id()),
              random_level(), "test_file.cpp", 42);
    });
  }
  std::thread t2([&log]() {
    for (int i = 0; i < 2; ++i) {
      log.set_min_level(random_level());
      std::this_thread::sleep_for(std::chrono::milliseconds(1000));
    }
  });

  for (auto &t : workers) {
    t.join();
  }

  t2.join();

  return EXIT_SUCCESS;
}
