#pragma once

#include <atomic>
#include <chrono>
#include <cstdio>
#include <ctime>
#include <fmt/core.h>
#include <fmt/format.h>
#include <fstream>
#include <iomanip>
#include <mutex>
#include <stdexcept>
#include <string>

namespace logalter {

enum class LogLevel { DEBUG, INFO, WARNING, ERROR, CRITICAL };

class Logger {
protected:
  std::mutex log_mutex;
  std::string loglevel_to_string(LogLevel level);
  std::atomic<logalter::LogLevel> min_level = LogLevel::INFO;

public:
  virtual ~Logger() = default;
  virtual void log(const std::string &message, LogLevel level, const char *file,
                   int line) = 0;

  std::string format_timestamp();
  std::string format_line_message(const std::string &color_code,
                                  const std::string &timestamp,
                                  const std::string &level_str,
                                  const char *file, int line,
                                  const std::string &message);

  logalter::LogLevel
  get_min_level(std::memory_order order = std::memory_order_relaxed) const {
    return min_level.load(order);
  }
  void set_min_level(logalter::LogLevel value,
                     std::memory_order order = std::memory_order_relaxed) {
    min_level.store(value, order);
  }
};

} // namespace logalter

#define LOGALTER(logger, level, message)                                       \
  (logger).log(message, level, __FILE__, __LINE__)
#define LOGALTER_DEBUG(logger, message)                                        \
  LOGALTER(logger, logalter::LogLevel::DEBUG, message)
#define LOGALTER_INFO(logger, message)                                         \
  LOGALTER(logger, logalter::LogLevel::INFO, message)
#define LOGALTER_WARNING(logger, message)                                      \
  LOGALTER(logger, logalter::LogLevel::WARNING, message)
#define LOGALTER_ERROR(logger, message)                                        \
  LOGALTER(logger, logalter::LogLevel::ERROR, message)
#define LOGALTER_CRITICAL(logger, message)                                     \
  LOGALTER(logger, logalter::LogLevel::CRITICAL, message)
