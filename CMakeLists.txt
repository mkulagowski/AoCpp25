cmake_minimum_required(VERSION 3.10)
project(AdventOfCode2025)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Automatically find all .cpp files in the current directory
file(GLOB AOC_SOURCES "day*.cpp")

# Create an executable for each .cpp file
foreach(source_file ${AOC_SOURCES})
    # Get the filename without extension
    get_filename_component(exec_name ${source_file} NAME_WE)
    
    # Create executable
    add_executable(${exec_name} ${source_file})
    
    # Optional: Add common compile options
    target_compile_options(${exec_name} PRIVATE
        $<$<CXX_COMPILER_ID:MSVC>:/W4>
        $<$<NOT:$<CXX_COMPILER_ID:MSVC>>:-Wall -Wextra -pedantic>
    )
endforeach()
