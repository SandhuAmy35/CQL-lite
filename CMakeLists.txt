cmake_minimum_required(VERSION 3.10)
project(CppDBMS)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

# Add the include directory so files can find the headers
include_directories(include)

# Compile all source files into the executable
add_executable(godbms 
    src/main.cpp 
    src/mmap.cpp 
    src/freelist.cpp 
    src/btree.cpp 
    src/db.cpp
)
