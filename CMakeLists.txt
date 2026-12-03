cmake_minimum_required(VERSION 3.16)
project(
  logalter
  VERSION 0.1.0
  LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(GNUInstallDirs)
include(CMakePackageConfigHelpers)

find_package(fmt CONFIG REQUIRED)
find_package(Threads REQUIRED)

add_library(logalter STATIC
  src/logger.cc
  src/logger_console.cc
  src/logger_file.cc
)

add_library(logalter::logalter ALIAS logalter)

target_include_directories(logalter
  PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
)

target_link_libraries(logalter
  PUBLIC
    fmt::fmt
    Threads::Threads
)

if(MSVC)
  target_compile_options(logalter PRIVATE /W4)
else()
  target_compile_options(logalter PRIVATE -Wall -Wextra -Wpedantic)
endif()

install(TARGETS logalter
  EXPORT logalterTargets
  ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
  LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
  RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

install(DIRECTORY include/
  DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
)

install(EXPORT logalterTargets
  FILE logalterTargets.cmake
  NAMESPACE logalter::
  DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/logalter
)

configure_package_config_file(
  ${CMAKE_CURRENT_SOURCE_DIR}/cmake/logalterConfig.cmake.in
  ${CMAKE_CURRENT_BINARY_DIR}/logalterConfig.cmake
  INSTALL_DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/logalter
)

write_basic_package_version_file(
  ${CMAKE_CURRENT_BINARY_DIR}/logalterConfigVersion.cmake
  VERSION ${PROJECT_VERSION}
  COMPATIBILITY SameMajorVersion
)

install(
  FILES
    ${CMAKE_CURRENT_BINARY_DIR}/logalterConfig.cmake
    ${CMAKE_CURRENT_BINARY_DIR}/logalterConfigVersion.cmake
  DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/logalter
)
