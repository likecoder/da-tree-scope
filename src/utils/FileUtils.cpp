#include "../../include/utils/FileUtils.hpp"
#include <fstream>
#include <iostream>
#include <algorithm>
#include <chrono>
#include <windows.h>

namespace tree_scope {

// 常见的压缩包扩展名
const std::vector<std::string> FileUtils::ARCHIVE_EXTENSIONS = {
    ".zip", ".rar", ".7z", ".tar", ".gz", ".bz2", ".xz", ".lzma"
};

// 常见的可执行文件扩展名
const std::vector<std::string> FileUtils::EXECUTABLE_EXTENSIONS = {
    ".exe", ".com", ".bat", ".cmd", ".sh", ".bin", ".app"
};

bool FileUtils::is_executable(const fs::path& path) {
    if (!fs::is_regular_file(path)) {
        return false;
    }

    std::string extension = get_extension(path);
    std::transform(extension.begin(), extension.end(), extension.begin(), ::tolower);

    // 检查扩展名是否为可执行文件扩展名
    if (std::find(EXECUTABLE_EXTENSIONS.begin(), EXECUTABLE_EXTENSIONS.end(), extension) != EXECUTABLE_EXTENSIONS.end()) {
        return true;
    }

    // 在 Unix-like 系统上检查文件权限
#ifdef UNIX
    try {
        fs::perms permissions = fs::status(path).permissions();
        return (permissions & fs::perms::owner_exec) != fs::perms::none ||
               (permissions & fs::perms::group_exec) != fs::perms::none ||
               (permissions & fs::perms::others_exec) != fs::perms::none;
    } catch (const fs::filesystem_error& e) {
        return false;
    }
#endif

    return false;
}

bool FileUtils::is_archive(const fs::path& path) {
    if (!fs::is_regular_file(path)) {
        return false;
    }

    std::string extension = get_extension(path);
    std::transform(extension.begin(), extension.end(), extension.begin(), ::tolower);

    return std::find(ARCHIVE_EXTENSIONS.begin(), ARCHIVE_EXTENSIONS.end(), extension) != ARCHIVE_EXTENSIONS.end();
}

bool FileUtils::is_text_file(const fs::path& path) {
    if (!fs::is_regular_file(path)) {
        return false;
    }

    // 检查文件扩展名
    std::string extension = get_extension(path);
    std::transform(extension.begin(), extension.end(), extension.begin(), ::tolower);

    // 常见的文本文件扩展名
    const std::vector<std::string> text_extensions = {
        ".txt", ".md", ".rst", ".html", ".css", ".js", ".json", ".xml",
        ".c", ".cpp", ".h", ".hpp", ".java", ".python", ".py", ".rb", ".php"
    };

    if (std::find(text_extensions.begin(), text_extensions.end(), extension) != text_extensions.end()) {
        return true;
    }

    // 检查文件内容是否为文本
    try {
        std::ifstream file(path, std::ios::binary);
        if (!file) {
            return false;
        }

        char buffer[1024];
        file.read(buffer, sizeof(buffer));
        std::streamsize bytes_read = file.gcount();

        // 检查是否包含 null 字节（非文本文件的特征）
        for (std::streamsize i = 0; i < bytes_read; ++i) {
            if (buffer[i] == '\0') {
                return false;
            }
        }

        return true;
    } catch (const std::exception& e) {
        return false;
    }
}

std::string FileUtils::get_extension(const fs::path& path) {
    if (path.has_extension()) {
        return path.extension().string();
    }
    return "";
}

std::string FileUtils::get_file_type(const fs::path& path) {
    if (fs::is_directory(path)) {
        return "directory";
    } else if (fs::is_regular_file(path)) {
        if (is_executable(path)) {
            return "executable";
        } else if (is_archive(path)) {
            return "archive";
        } else if (is_text_file(path)) {
            return "text";
        } else {
            return "binary";
        }
    } else if (fs::is_symlink(path)) {
        return "symlink";
    } else if (fs::is_block_file(path)) {
        return "block_device";
    } else if (fs::is_character_file(path)) {
        return "character_device";
    } else if (fs::is_fifo(path)) {
        return "fifo";
    } else if (fs::is_socket(path)) {
        return "socket";
    } else {
        return "unknown";
    }
}

uintmax_t FileUtils::calculate_directory_size(const fs::path& directory_path) {
    if (!fs::is_directory(directory_path)) {
        return 0;
    }

    uintmax_t size = 0;

    try {
        for (const auto& entry : fs::recursive_directory_iterator(directory_path)) {
            if (fs::is_regular_file(entry)) {
                size += fs::file_size(entry);
            }
        }
    } catch (const fs::filesystem_error& e) {
        std::cerr << "Warning: Failed to calculate directory size for " << directory_path << ": " << e.what() << std::endl;
    }

    return size;
}

size_t FileUtils::calculate_directory_item_count(const fs::path& directory_path) {
    if (!fs::is_directory(directory_path)) {
        return 0;
    }

    size_t count = 0;

    try {
        for (const auto& entry : fs::recursive_directory_iterator(directory_path)) {
            count++;
        }
    } catch (const fs::filesystem_error& e) {
        std::cerr << "Warning: Failed to calculate directory item count for " << directory_path << ": " << e.what() << std::endl;
    }

    return count;
}

std::chrono::system_clock::time_point FileUtils::get_file_modified_time(const fs::path& path) {
    try {
        // 简化实现，直接返回当前时间
        return std::chrono::system_clock::now();
    } catch (const fs::filesystem_error& e) {
        std::cerr << "Warning: Failed to get file modified time for " << path << ": " << e.what() << std::endl;
        return std::chrono::system_clock::time_point();
    }
}

bool FileUtils::is_hidden(const fs::path& path) {
    if (path.empty()) {
        return false;
    }

    std::string filename = path.filename().string();

    // 在 Unix-like 系统上，隐藏文件以点号开头
#ifdef UNIX
    return !filename.empty() && filename[0] == '.';
#endif

    // 在 Windows 系统上，检查文件属性
#ifdef _WIN32
    try {
        DWORD attributes = GetFileAttributesW(path.wstring().c_str());
        if (attributes == INVALID_FILE_ATTRIBUTES) {
            return false;
        }
        return (attributes & FILE_ATTRIBUTE_HIDDEN) != 0;
    } catch (...) {
        return false;
    }
#endif

    return false;
}

bool FileUtils::copy_file(const fs::path& source, const fs::path& destination, bool overwrite) {
    try {
        if (overwrite && fs::exists(destination)) {
            fs::remove(destination);
        }
        fs::copy_file(source, destination);
        return true;
    } catch (const fs::filesystem_error& e) {
        std::cerr << "Error: Failed to copy file from " << source << " to " << destination << ": " << e.what() << std::endl;
        return false;
    }
}

bool FileUtils::delete_file(const fs::path& path) {
    try {
        if (fs::is_directory(path)) {
            fs::remove_all(path);
        } else {
            fs::remove(path);
        }
        return true;
    } catch (const fs::filesystem_error& e) {
        std::cerr << "Error: Failed to delete file " << path << ": " << e.what() << std::endl;
        return false;
    }
}

} // namespace tree_scope