#include "../include/logger_console.hpp"

#include <fmt/core.h>
#include <fmt/format.h>
#include <mutex>
#include <string>

namespace logalter {

void LoggerConsole::log(const std::string &message, logalter::LogLevel level,
                        const char *file, int line) {

  if (level < get_min_level()) {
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
  std::string formatted_line = format_line_message(
      color_code, timestamp, level_str, file, line, message);

  std::lock_guard<std::mutex> guard(log_mutex);
  fmt::println("{}\033[0m", formatted_line);
}
}; // namespace logalter
