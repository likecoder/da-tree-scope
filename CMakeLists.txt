cmake_minimum_required(VERSION 3.14)
project(tree-scope CXX)

# 设置C++17标准
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# 确保构建目录存在
file(MAKE_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}/bin)

# 设置输出目录
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}/bin)

# 添加源文件
file(GLOB_RECURSE SOURCES "src/*.cpp")

# 添加可执行文件
add_executable(tree-scope ${SOURCES})

# 包含头文件目录
target_include_directories(tree-scope PRIVATE src)

# 针对不同平台的设置
if(WIN32)
    # Windows特定设置
    target_compile_definitions(tree-scope PRIVATE NOMINMAX WIN32_LEAN_AND_MEAN)
elseif(UNIX)
    # Linux/macOS特定设置
    target_link_libraries(tree-scope PRIVATE stdc++fs)
endif()

# 安装规则
install(TARGETS tree-scope DESTINATION bin)
