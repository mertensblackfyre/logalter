#include "../include/logger_file.hpp"
#include <fmt/base.h>

namespace logalter {

LoggerFile::LoggerFile(const char *path, const char *mode)
    : file_path(std::fopen(path, mode)) {
  if (!file_path)
    throw std::runtime_error("Could not open file");
};

LoggerFile::~LoggerFile() {
  if (file_path)
    std::fclose(file_path);
}
} // namespace logalter
