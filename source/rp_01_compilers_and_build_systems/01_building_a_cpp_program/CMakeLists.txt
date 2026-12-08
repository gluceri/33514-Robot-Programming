cmake_minimum_required (VERSION 4.5.1)

project (rp-001)

include_directories(${OPENGL_INCLUDE_DIRS} ${GLUT_INCLUDE_DIRS})

add_executable(hello_world_cm
    hello_world.cpp other_file.cpp
)
set_target_properties(hello_world_cm PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/executables"
)
target_link_libraries(hello_world_cm
    m
)
