cmake_minimum_required(VERSION 3.20)
project(secure_payment_instruction_engine LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(payment_engine src/payment_engine.cpp)
target_include_directories(payment_engine PUBLIC include)
if(MSVC)
  target_compile_options(payment_engine PRIVATE /W4 /permissive-)
else()
  target_compile_options(payment_engine PRIVATE -Wall -Wextra -Wpedantic -Werror)
endif()

add_executable(payment_demo src/main.cpp)
target_link_libraries(payment_demo PRIVATE payment_engine)

add_executable(payment_engine_tests tests/payment_engine_tests.cpp)
target_link_libraries(payment_engine_tests PRIVATE payment_engine)

enable_testing()
add_test(NAME payment_engine_tests COMMAND payment_engine_tests)
