cmake_minimum_required(VERSION 3.16)
project(hw_2_apply_function LANGUAGES CXX)

include(FetchContent)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(apply_function INTERFACE)
target_include_directories(apply_function INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/include)

include(CTest)
if(BUILD_TESTING)
  find_package(GTest QUIET)
  if(NOT GTest_FOUND)
    FetchContent_Declare(
      googletest
      GIT_REPOSITORY https://github.com/google/googletest.git
      GIT_TAG v1.14.0
      GIT_SHALLOW TRUE
    )
    set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
    FetchContent_MakeAvailable(googletest)
  endif()

  add_executable(apply_function_tests tests/apply_function_test.cpp)
  target_link_libraries(apply_function_tests PRIVATE apply_function GTest::gtest_main)

  include(GoogleTest)
  gtest_discover_tests(apply_function_tests)
endif()

option(BUILD_BENCHMARKS "Build benchmark target" ON)
if(BUILD_BENCHMARKS)
  find_package(benchmark QUIET)
  if(NOT benchmark_FOUND)
    set(BENCHMARK_ENABLE_TESTING OFF CACHE BOOL "" FORCE)
    FetchContent_Declare(
      googlebenchmark
      GIT_REPOSITORY https://github.com/google/benchmark.git
      GIT_TAG v1.8.3
      GIT_SHALLOW TRUE
    )
    FetchContent_MakeAvailable(googlebenchmark)
  endif()

  add_executable(apply_function_benchmark benchmarks/apply_function_benchmark.cpp)
  target_link_libraries(apply_function_benchmark PRIVATE apply_function benchmark::benchmark)
endif()
