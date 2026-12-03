## logalter

logalter is a simple and flexible logging system for C++ applications.

### Features

* Multiple log levels support
* Different colors depending on the log level
* Supports file logging

### Dependencies

---

* gcc
* cmake
* fmt

### Usage

---

### Build and Install

```bash
git clone https://github.com/mertensblackfyre/logalter
cd logalter
cmake -B build -DCMAKE_BUILD_TYPE=Release -DCMAKE_INSTALL_PREFIX=/usr/local
cmake --build build -j
sudo cmake --install build

```

### Use in Another Project

In your project's `CMakeLists.txt`:

```cmake
find_package(logalter CONFIG REQUIRED)
target_link_libraries(your_target PRIVATE logalter::logalter)

```

If installed to a custom prefix (for example `/tmp/logalter-pkg`), configure the downstream project with `-DCMAKE_PREFIX_PATH=/tmp/logalter-pkg`.
