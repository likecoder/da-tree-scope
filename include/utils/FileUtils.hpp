#ifndef FILE_UTILS_HPP
#define FILE_UTILS_HPP

#include <filesystem>
#include <string>
#include <vector>
#include <chrono>

namespace tree_scope {
namespace fs = std::filesystem;

// 文件工具类
class FileUtils {
public:
    FileUtils() = default;
    ~FileUtils() = default;

    // 检查文件是否为可执行文件
    static bool is_executable(const fs::path& path);
    
    // 检查文件是否为压缩包
    static bool is_archive(const fs::path& path);
    
    // 检查文件是否为文本文件
    static bool is_text_file(const fs::path& path);
    
    // 获取文件扩展名
    static std::string get_extension(const fs::path& path);
    
    // 获取文件类型描述
    static std::string get_file_type(const fs::path& path);
    
    // 计算目录大小
    static uintmax_t calculate_directory_size(const fs::path& directory_path);
    
    // 计算目录中的项目总数
    static size_t calculate_directory_item_count(const fs::path& directory_path);
    
    // 获取文件修改时间
    static std::chrono::system_clock::time_point get_file_modified_time(const fs::path& path);
    
    // 检查路径是否为隐藏文件或目录
    static bool is_hidden(const fs::path& path);
    
    // 复制文件
    static bool copy_file(const fs::path& source, const fs::path& destination, bool overwrite = false);
    
    // 删除文件
    static bool delete_file(const fs::path& path);

private:
    // 常见的压缩包扩展名
    static const std::vector<std::string> ARCHIVE_EXTENSIONS;
    
    // 常见的可执行文件扩展名
    static const std::vector<std::string> EXECUTABLE_EXTENSIONS;
};

} // namespace tree_scope

#endif // FILE_UTILS_HPP