cmake_minimum_required(VERSION 3.10)
project(tree-scope)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 检查操作系统
if(WIN32)
    add_definitions(-D_WIN32_WINNT=0x0601)
else()
    add_definitions(-DUNIX)
endif()

# 查找所需的库
find_package(Threads REQUIRED)

# 源文件
set(SOURCES
    src/main.cpp
    src/DirectoryTree.cpp
    src/FileSystemWalker.cpp
    src/renderers/Renderer.cpp
    src/renderers/ConsoleRenderer.cpp
    src/renderers/MarkdownRenderer.cpp
    src/renderers/JsonRenderer.cpp
    src/utils/FileUtils.cpp
    src/utils/StringUtils.cpp
    src/utils/SizeFormatter.cpp
)

# 头文件
set(HEADERS
    include/DirectoryTree.hpp
    include/FileSystemWalker.hpp
    include/renderers/Renderer.hpp
    include/renderers/ConsoleRenderer.cpp
    include/renderers/MarkdownRenderer.hpp
    include/renderers/JsonRenderer.hpp
    include/utils/FileUtils.hpp
    include/utils/StringUtils.hpp
    include/utils/SizeFormatter.hpp
    include/Config.hpp
)

# 可执行文件
add_executable(tree-scope ${SOURCES} ${HEADERS})

# 包含目录
target_include_directories(tree-scope PRIVATE include)

# 链接库
target_link_libraries(tree-scope Threads::Threads)

# 安装目标
install(TARGETS tree-scope DESTINATION bin)

# 打包
set(CPACK_PACKAGE_NAME "tree-scope")
set(CPACK_PACKAGE_VERSION "1.0.0")
set(CPACK_PACKAGE_DESCRIPTION_SUMMARY "Cross-platform disk directory tree generator")
set(CPACK_PACKAGE_CONTACT "example@example.com")

if(WIN32)
    set(CPACK_GENERATOR "NSIS")
elseif(UNIX)
    set(CPACK_GENERATOR "DEB")
    set(CPACK_DEBIAN_PACKAGE_MAINTAINER "example@example.com")
endif()

include(CPack)