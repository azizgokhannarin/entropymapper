cmake_minimum_required(VERSION 3.10)
project(EntropyMapper LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_FLAGS_RELEASE "-O3")

# Source files
set(SOURCES
    main.cpp
    EntropyAnalyzer.cpp
)

set(HEADERS
    EntropyAnalyzer.h
)

# Create executable
add_executable(EntropyMapper ${SOURCES} ${HEADERS})

# Compiler flags
if(MSVC)
    target_compile_options(EntropyMapper PRIVATE /W4)
else()
    target_compile_options(EntropyMapper PRIVATE -Wall -Wextra -Wpedantic)
endif()

# Installation
install(TARGETS EntropyMapper
    DESTINATION bin)
