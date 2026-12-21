cmake_minimum_required (VERSION 4.5.1)
project (metaprogramming_01)

add_executable(meta01 vecT.cpp meta01.cpp)
set_target_properties(meta01 PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/executables"
)
target_link_libraries(meta01
  m
)


add_executable(meta02 mergesort.cpp meta02.cpp)
set_target_properties(meta02 PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/executables"
)
target_link_libraries(meta02
  m
)


add_executable(list01 list.cpp)
set_target_properties(list01 PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/executables"
)
target_link_libraries(list01
  m
)
