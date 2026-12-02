#include "../include/logger.hpp"
#include <chrono>
#include <ctime>
#include <fmt/core.h>
#include <mutex>
#include <string>

class LoggerConsole : logalter::Logger {

public:
  void log(const std::string &message, logalter::LogLevel level,
           const char *file, int line) {

    std::lock_guard<std::mutex> guard(log_mutex);

    auto now = std::chrono::system_clock::now();
    std::time_t now_time = std::chrono::system_clock::to_time_t(now);
    std::tm now_tm = *std::localtime(&now_time);

    std::string color_code;
    switch (level) {
    case logalter::LogLevel::DEBUG:
      color_code = "\033[36m"; // Cyan
      break;
    case logalter::LogLevel::INFO:
      color_code = "\033[0m";
      break;
    case logalter::LogLevel::WARNING:
      color_code = "\033[33m"; // Yellow
      break;
    case logalter::LogLevel::ERROR:
      color_code = "\033[31m"; // Red
      break;
    case logalter::LogLevel::CRITICAL:
      color_code = "\033[35m"; // Magenta
      break;
    default:
      color_code = "\033[0m"; // Reset
      break;
    }

    std::string level_str = loglevel_to_string(level);

    fmt::println("{}[ {} ][{}]", color_code,
                 std::put_time(&now_tm, "%Y-%m-%d %H:%M:%S"), level_str);

    if (file != nullptr) {

      fmt::println("[ {} : {} ]", file, line);
    }

    fmt::println(" {} \033[0m", message);
  }
};
