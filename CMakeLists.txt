cmake_minimum_required(VERSION 3.16)

project(matrix_project LANGUAGES CXX)

enable_testing()

add_library(matrix src/matrix.cpp)
target_include_directories(matrix PUBLIC include)
target_compile_features(matrix PUBLIC cxx_std_17)

add_executable(matrix_demo src/main.cpp)
target_link_libraries(matrix_demo PRIVATE matrix)

add_executable(matrix_tests tests/matrix_tests.cpp)
target_link_libraries(matrix_tests PRIVATE matrix)

add_test(NAME matrix_tests COMMAND matrix_tests)
