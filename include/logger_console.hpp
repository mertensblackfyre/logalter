#pragma once

#include "logger.hpp"

namespace logalter {

class LoggerConsole : public logalter::Logger {
private:
  virtual std::string format_timestamp();

public:
  virtual void log(const std::string &message, logalter::LogLevel level,
                   const char *file, int line) override;
};

} // namespace logalter
