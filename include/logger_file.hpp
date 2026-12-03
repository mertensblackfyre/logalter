#pragma once

#include "logger.hpp"

namespace logalter {
class LoggerFile : public logalter::Logger {
private:
  std::FILE *file_path;
  std::mutex file_mutex_;

public:
  explicit LoggerFile(const char *path, const char *mode);
  ~LoggerFile();
  LoggerFile(const LoggerFile &) = delete;
  LoggerFile &operator=(const LoggerFile &) = delete;

  virtual void log(const std::string &message, logalter::LogLevel level,
                   const char *file, int line) override;
};
} // namespace logalter
