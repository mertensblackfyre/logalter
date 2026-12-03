#pragma once

#include "logger.hpp"

namespace logalter {

class LoggerConsole : public logalter::Logger {

public:
  virtual void log(const std::string &message, logalter::LogLevel level,
                   const char *file, int line) override;
};

} // namespace logalter
