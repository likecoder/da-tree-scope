#ifndef FILE_SYSTEM_WALKER_HPP
#define FILE_SYSTEM_WALKER_HPP

#include <filesystem>
#include <vector>
#include <functional>
#include "Config.hpp"

namespace tree_scope {
namespace fs = std::filesystem;

// 文件系统遍历器类
class FileSystemWalker {
public:
    FileSystemWalker() = default;
    ~FileSystemWalker() = default;

    // 遍历目录并执行回调函数
    using WalkCallback = std::function<void(const fs::path&, int)>;
    void walk(const fs::path& root_path, int max_depth, const WalkCallback& callback) const;
    
    // 获取目录中的所有条目
    std::vector<fs::path> get_entries(const fs::path& directory_path, const Config& config) const;
    
    // 检查路径是否为隐藏文件或目录
    bool is_hidden(const fs::path& path) const;
    
    // 检查路径是否在黑名单中
    bool is_blacklisted(const fs::path& path, const std::vector<std::string>& blacklist) const;

private:
    // 递归遍历目录
    void walk_recursive(const fs::path& current_path, int current_depth, int max_depth, const WalkCallback& callback) const;
};

} // namespace tree_scope

#endif // FILE_SYSTEM_WALKER_HPP