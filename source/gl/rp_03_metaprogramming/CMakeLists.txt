cmake_minimum_required (VERSION 4.5.1)
project (metaprogramming_01)

add_executable(meta01 vecT.cpp meta01.cpp)
set_target_properties(meta01 PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/executables"
)
target_link_libraries(meta01
  m
)
