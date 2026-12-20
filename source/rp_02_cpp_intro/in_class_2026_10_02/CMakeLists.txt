cmake_minimum_required (VERSION 4.5.1)
project (2026_10_02)

add_executable(matrix_f 04_matrix_f.cpp)
add_executable(vec_f 04_vec_f.cpp)

set_target_properties(matrix_f PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/executables"
)
set_target_properties(vec_f PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/executables"
)
#
target_link_libraries(matrix_f
  m
)
target_link_libraries(vec_f
  m
)


