


g++ -std=c++17 -Wall -O1 -fsanitize=thread -g -Wextra -pthread -Iinclude src/main.cc src/logger.cc src/logger_console.cc -lfmt -o logalter_test
./logalter_test
