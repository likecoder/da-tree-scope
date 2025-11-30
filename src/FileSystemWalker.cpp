#include "../include/FileSystemWalker.hpp"
#include "../include/utils/FileUtils.hpp"
#include <algorithm>
#include <iostream>

namespace tree_scope {

void FileSystemWalker::walk(const fs::path& root_path, int max_depth, const WalkCallback& callback) const {
    if (!fs::exists(root_path)) {
        std::cerr << "Error: Path " << root_path << " does not exist." << std::endl;
        return;
    }

    if (!fs::is_directory(root_path)) {
        std::cerr << "Error: Path " << root_path << " is not a directory." << std::endl;
        return;
    }

    walk_recursive(root_path, 0, max_depth, callback);
}

void FileSystemWalker::walk_recursive(const fs::path& current_path, int current_depth, int max_depth, const WalkCallback& callback) const {
    // 检查是否超过最大深度
    if (max_depth >= 0 && current_depth > max_depth) {
        return;
    }

    // 执行回调函数
    callback(current_path, current_depth);

    // 如果是目录，继续遍历子目录
    if (fs::is_directory(current_path)) {
        try {
            for (const auto& entry : fs::directory_iterator(current_path)) {
                walk_recursive(entry.path(), current_depth + 1, max_depth, callback);
            }
        } catch (const fs::filesystem_error& e) {
            std::cerr << "Warning: Failed to access directory " << current_path << ": " << e.what() << std::endl;
        }
    }
}

std::vector<fs::path> FileSystemWalker::get_entries(const fs::path& directory_path, const Config& config) const {
    std::vector<fs::path> entries;

    if (!fs::is_directory(directory_path)) {
        return entries;
    }

    try {
        for (const auto& entry : fs::directory_iterator(directory_path)) {
            const fs::path& path = entry.path();

            // 检查是否为隐藏文件或目录
            if (!config.show_hidden && is_hidden(path)) {
                continue;
            }

            // 检查是否在黑名单中
            if (is_blacklisted(path, config.blacklist)) {
                continue;
            }

            entries.push_back(path);
        }
    } catch (const fs::filesystem_error& e) {
        std::cerr << "Warning: Failed to read directory " << directory_path << ": " << e.what() << std::endl;
    }

    return entries;
}

bool FileSystemWalker::is_hidden(const fs::path& path) const {
    return FileUtils::is_hidden(path);
}

bool FileSystemWalker::is_blacklisted(const fs::path& path, const std::vector<std::string>& blacklist) const {
    if (blacklist.empty()) {
        return false;
    }

    std::string filename = path.filename().string();

    for (const auto& pattern : blacklist) {
        if (filename == pattern) {
            return true;
        }
    }

    return false;
}

} // namespace tree_scope