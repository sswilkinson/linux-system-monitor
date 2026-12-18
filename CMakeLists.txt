
cmake_minimum_required(VERSION 3.20)

project(LinuxSystemMonitor
    VERSION 0.1.0
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

# Shared functionality
add_library(memory_info
    src/memory_info.cpp
)

target_include_directories(memory_info PUBLIC
    include
)

target_compile_options(memory_info PRIVATE
    -Wall
    -Wextra
    -Wpedantic
)

# Application
add_executable(system-monitor
    src/main.cpp
)

target_link_libraries(system-monitor PRIVATE
    memory_info
)

target_compile_options(system-monitor PRIVATE
    -Wall
    -Wextra
    -Wpedantic
)

# Parser tests
add_executable(parser_tests
    tests/parser_tests.cpp
)

target_link_libraries(parser_tests PRIVATE memory_info)

add_test(NAME parser_tests COMMAND parser_tests)

# Formatter tests
add_executable(formatter_tests
    tests/formatter_tests.cpp
)

target_link_libraries(formatter_tests PRIVATE memory_info)

add_test(NAME formatter_tests COMMAND formatter_tests)

# File-reading tests
add_executable(file_reader_tests
    tests/file_reader_tests.cpp
)

target_link_libraries(file_reader_tests PRIVATE memory_info)

add_test(NAME file_reader_tests COMMAND file_reader_tests)

# /proc/meminfo Integration tests
add_executable(proc_meminfo_integration_tests
    tests/proc_meminfo_integration_tests.cpp
)

target_link_libraries(proc_meminfo_integration_tests PRIVATE memory_info)

add_test(NAME proc_meminfo_integration_tests COMMAND proc_meminfo_integration_tests)
