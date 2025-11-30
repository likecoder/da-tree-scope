#pragma once
#include <string>
#include <filesystem>
#include <chrono>

namespace treescope {

class FileMetadata {
public:
    FileMetadata(const std::filesystem::path& path);
    
    // 基本属性访问器
    const std::filesystem::path& GetPath() const { return path_; }
    std::string GetName() const { return path_.filename().string(); }
    bool IsDirectory() const { return is_directory_; }
    bool IsHidden() const { return is_hidden_; }
    
    // 大小相关
    uintmax_t GetSize() const { return size_; }
    std::string GetHumanReadableSize() const;
    uintmax_t GetItemCount() const { return item_count_; }
    
    // 时间相关
    std::chrono::system_clock::time_point GetLastModifiedTime() const { return last_modified_; }
    std::string GetFormattedTime() const;
    
    // 文件类型
    std::string GetExtension() const;
    bool IsExecutable() const;
    bool IsCompressed() const;
    
    // 递归计算目录大小和项目数
    void CalculateDirectoryInfo(size_t max_depth = std::numeric_limits<size_t>::max());
    
private:
    std::filesystem::path path_;
    bool is_directory_;
    bool is_hidden_;
    uintmax_t size_;         // 字节数
    uintmax_t item_count_;   // 包含的项目总数
    std::chrono::system_clock::time_point last_modified_;
    
    // 检查文件是否为隐藏文件
    bool CheckHidden(const std::filesystem::path& path) const;
    
    // 格式化字节数为人类可读格式
    std::string FormatSize(uintmax_t bytes) const;
};

} // namespace treescope
