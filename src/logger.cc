#include "../include/logger.hpp"

namespace logalter {

std::string Logger::format_timestamp() {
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

std::string Logger::format_line_message(const std::string &color_code,
                                        const std::string &timestamp,
                                        const std::string &level_str,
                                        const char *file, int line,
                                        const std::string &message) {

  if (color_code != "") {
    return fmt::format("{}[ {} ][{}] [ {}:{} ] {}", color_code, timestamp,
                       level_str, file ? file : "", line, message);
  }

  return fmt::format("[ {} ][{}] [ {}:{} ] {}", timestamp, level_str,
                     file ? file : "", line, message);
  ;
};
std::string Logger::loglevel_to_string(LogLevel level) {
  switch (level) {
  case LogLevel::DEBUG:
    return "DEBUG";
  case LogLevel::INFO:
    return "INFO";
  case LogLevel::WARNING:
    return "WARNING";
  case LogLevel::ERROR:
    return "ERROR";
  case LogLevel::CRITICAL:
    return "CRITICAL";
  default:
    return "UNKNOWN";
  }
}
} // namespace logalter
