cmake_minimum_required(VERSION 3.14)
project(tree-scope VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Add executable
add_executable(tree-scope src/main.cpp)

# Include directories
target_include_directories(tree-scope PRIVATE include)

# Link filesystem library (for C++17 filesystem)
if(MSVC)
    target_link_libraries(tree-scope PRIVATE stdc++fs)
else()
    target_link_libraries(tree-scope PRIVATE stdc++fs)
endif()

# Add compile options
if(MSVC)
    target_compile_options(tree-scope PRIVATE /W4 /WX)
else()
    target_compile_options(tree-scope PRIVATE -Wall -Wextra -Wpedantic -Werror)
endif()
