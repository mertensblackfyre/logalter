#include "../include/logger_console.hpp"

#include <chrono>
#include <ctime>
#include <fmt/core.h>
#include <fmt/format.h>
#include <iomanip>
#include <mutex>
#include <sstream>
#include <string>

namespace logalter {

std::string LoggerConsole::format_timestamp() {
  const auto now = std::chrono::system_clock::now();
  const std::time_t now_time = std::chrono::system_clock::to_time_t(now);

  std::tm tm_buf{};
  if (localtime_r(&now_time, &tm_buf) == nullptr) {
    return "0000-00-00 00:00:00";
  }

  std::ostringstream oss;
  oss << std::put_time(&tm_buf, "%Y-%m-%d %H:%M:%S");
  return oss.str();
}

void LoggerConsole::log(const std::string &message, logalter::LogLevel level,
                        const char *file, int line) {

  if (level <= get_min_level()) {
    return;
  }

  std::string timestamp = format_timestamp();

  std::string color_code;
  switch (level) {
  case logalter::LogLevel::DEBUG:
    color_code = "\033[36m";
    break;
  case logalter::LogLevel::INFO:
    color_code = "\033[0m";
    break;
  case logalter::LogLevel::WARNING:
    color_code = "\033[33m";
    break;
  case logalter::LogLevel::ERROR:
    color_code = "\033[31m";
    break;
  case logalter::LogLevel::CRITICAL:
    color_code = "\033[35m";
    break;
  default:
    color_code = "\033[0m";
    break;
  }

  std::string level_str = loglevel_to_string(level);
  std::string formatted_line =
      fmt::format("{}[ {} ][{}] [ {}:{} ] {}", color_code, timestamp, level_str,
                  file ? file : "", line, message);

  std::lock_guard<std::mutex> guard(log_mutex);
  fmt::println("{}\033[0m", formatted_line);
}
}; // namespace logalter
