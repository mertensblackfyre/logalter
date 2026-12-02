#pragma once

#include <mutex>
#include <string>

namespace logalter {

enum class LogLevel { DEBUG, INFO, WARNING, ERROR, CRITICAL };

class Logger {
protected:
  std::mutex log_mutex;
  std::string loglevel_to_string(LogLevel level);

public:
  virtual ~Logger() = default;
  virtual void log(const std::string &message, LogLevel level, const char *file,
                   int line) = 0;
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
