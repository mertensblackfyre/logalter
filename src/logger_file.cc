#include "../include/logger_file.hpp"

#include <cerrno>
#include <cstdio>
#include <cstring>
#include <fmt/format.h>
#include <stdexcept>

namespace logalter {

LoggerFile::LoggerFile(const char *path, const char *mode)
    : file_path(nullptr) {
  if (!path || !mode) {
    throw std::invalid_argument("File path and mode must not be null");
  }
  file_path = std::fopen(path, mode);
  if (!file_path) {
    throw std::runtime_error(fmt::format("Could not open file '{}': {}", path,
                                         std::strerror(errno)));
  }
}

LoggerFile::~LoggerFile() {
  std::lock_guard<std::mutex> guard(file_mutex_);
  if (file_path != nullptr) {
    std::fclose(file_path);
    file_path = nullptr;
  }
}

void LoggerFile::log(const std::string &message, logalter::LogLevel level,
                     const char *file, int line) {
  if (!file_path)
    return;

  if (level < get_min_level())
    return;

  std::string timestamp = format_timestamp();
  std::string level_str = loglevel_to_string(level);
  std::string formatted_line =
      format_line_message("", timestamp, level_str, file, line, message);

  std::lock_guard<std::mutex> guard(file_mutex_);
  fmt::println(file_path, "{}", formatted_line);
}

} // namespace logalter
