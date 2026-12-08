#!/bin/bash
g++ -c hello_world.cpp
g++ -c other_file.cpp

g++ -o executables/hello_world hello_world.o other_file.o
