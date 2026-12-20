cmake_minimum_required (VERSION 4.5.1)
project (inheritance_01)

add_executable(i01 i01.cpp)
set_target_properties(i01 PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/executables"
)
target_link_libraries(i01
  m
)

add_executable(i02 i02.cpp)
set_target_properties(i02 PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/executables"
)
target_link_libraries(i02
  m
)

add_executable(i03 i03_lb.cpp)
set_target_properties(i03 PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/executables"
)
target_link_libraries(i03
  m
)

add_executable(d01 common.cpp d01.cpp)
set_target_properties(d01 PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/executables"
)
target_link_libraries(d01
  m
)

add_executable(m01 m01.cpp)
set_target_properties(m01 PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/executables"
)
target_link_libraries(m01
  m
)
