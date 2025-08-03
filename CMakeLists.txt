cmake_minimum_required(VERSION 3.15)
project(MySharedPtrProject VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(include)

# Build tests
add_executable(run_tests tests/test_my_shared_ptr.cpp)

# Build benchmark
add_executable(run_benchmark benchmarks/benchmark_vs_std.cpp)