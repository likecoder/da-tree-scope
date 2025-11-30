#include "file_metadata.h"
#include <iostream>
#include <iomanip>
#include <sstream>
#include <algorithm>
#include <numeric>
#include <regex>
#include <limits>

namespace treescope {

FileMetadata::FileMetadata(const std::filesystem::path& path) : path_(path) {
    try {
        auto status = std::filesystem::status(path);
        is_directory_ = std::filesystem::is_directory(status);
        is_hidden_ = CheckHidden(path);
        
        // 获取文件大小
        if (is_directory_) {
            size_ = 0;
            item_count_ = 0;
        } else {
            size_ = std::filesystem::file_size(path);
            item_count_ = 1;
        }
        
        // 获取修改时间
        last_modified_ = std::filesystem::last_write_time(path);
    } catch (const std::filesystem::filesystem_error& e) {
        // 处理可能的文件系统错误
        is_directory_ = false;
        is_hidden_ = false;
        size_ = 0;
        item_count_ = 0;
        std::cerr << "Error accessing " << path << ": " << e.what() << std::endl;
    }
}

void FileMetadata::CalculateDirectoryInfo(size_t max_depth) {
    if (!is_directory_ || max_depth == 0) {
        return;
    }
    
    try {
        for (const auto& entry : std::filesystem::directory_iterator(path_)) {
            try {
                FileMetadata child(entry.path());
                
                if (child.IsDirectory() && max_depth > 1) {
                    child.CalculateDirectoryInfo(max_depth - 1);
                }
                
                size_ += child.GetSize();
                item_count_ += child.GetItemCount();
            } catch (const std::filesystem::filesystem_error&) {
                // 忽略无法访问的文件
            }
        }
    } catch (const std::filesystem::filesystem_error&) {
        // 忽略无法访问的目录
    }
}

std::string FileMetadata::GetHumanReadableSize() const {
    return FormatSize(size_);
}

std::string FileMetadata::FormatSize(uintmax_t bytes) const {
    constexpr const char* units[] = {"B", "KB", "MB", "GB", "TB", "PB"};
    constexpr size_t unit_count = sizeof(units) / sizeof(units[0]);
    
    double size = static_cast<double>(bytes);
    size_t unit_index = 0;
    
    while (size >= 1024 && unit_index < unit_count - 1) {
        size /= 1024;
        unit_index++;
    }
    
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(unit_index == 0 ? 0 : 2) << size << " " << units[unit_index];
    return oss.str();
}

std::string FileMetadata::GetFormattedTime() const {
    auto time_t_last_modified = std::chrono::system_clock::to_time_t(last_modified_);
    std::tm local_tm;
    
#ifdef _WIN32
    localtime_s(&local_tm, &time_t_last_modified);
#else
    localtime_r(&time_t_last_modified, &local_tm);
#endif
    
    std::ostringstream oss;
    oss << std::put_time(&local_tm, "%Y-%m-%d %H:%M:%S");
    return oss.str();
}

std::string FileMetadata::GetExtension() const {
    if (is_directory_) {
        return "";
    }
    return path_.extension().string();
}

bool FileMetadata::IsExecutable() const {
    if (is_directory_) {
        return false;
    }
    
#ifdef _WIN32
    // Windows下检查常见可执行文件扩展名
    const std::vector<std::string> exe_extensions = {".exe", ".bat", ".cmd", ".com"};
    auto ext = GetExtension();
    std::transform(ext.begin(), ext.end(), ext.begin(), ::tolower);
    return std::find(exe_extensions.begin(), exe_extensions.end(), ext) != exe_extensions.end();
#else
    // Linux/macOS下检查执行权限
    try {
        return (std::filesystem::status(path_).permissions() & 
               (std::filesystem::perms::owner_exec | 
                std::filesystem::perms::group_exec | 
                std::filesystem::perms::others_exec)) != std::filesystem::perms::none;
    } catch (const std::filesystem::filesystem_error&) {
        return false;
    }
#endif
}

bool FileMetadata::IsCompressed() const {
    if (is_directory_) {
        return false;
    }
    
    const std::vector<std::string> compressed_extensions = {
        ".zip", ".rar", ".7z", ".tar", ".gz", ".bz2", ".xz", ".tgz", ".tbz2"
    };
    
    auto ext = GetExtension();
    std::transform(ext.begin(), ext.end(), ext.begin(), ::tolower);
    return std::find(compressed_extensions.begin(), compressed_extensions.end(), ext) != compressed_extensions.end();
}

bool FileMetadata::CheckHidden(const std::filesystem::path& path) const {
    std::string filename = path.filename().string();
    
    // Unix系统下以.开头的文件被视为隐藏文件
    if (!filename.empty() && filename[0] == '.') {
        return true;
    }
    
#ifdef _WIN32
    // Windows系统下检查文件属性
    DWORD attributes = GetFileAttributesW(path.wstring().c_str());
    if (attributes != INVALID_FILE_ATTRIBUTES && (attributes & FILE_ATTRIBUTE_HIDDEN)) {
        return true;
    }
#endif
    
    return false;
}

} // namespace treescope
