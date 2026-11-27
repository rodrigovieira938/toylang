cmake_minimum_required(VERSION 3.28)
project(toylang)

file(GLOB_RECURSE toylang_src "toylang/src/*.cpp" "toylang/src/*.hpp")
add_executable(toylang ${toylang_src})