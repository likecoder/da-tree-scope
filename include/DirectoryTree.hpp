#ifndef DIRECTORY_TREE_HPP
#define DIRECTORY_TREE_HPP

#include <string>
#include <vector>
#include <chrono>
#include <filesystem>
#include "Config.hpp"

namespace tree_scope {
namespace fs = std::filesystem;

// 目录树节点类型
enum class NodeType {
    FILE,       // 文件
    DIRECTORY   // 目录
};

// 目录树节点类
class TreeNode {
public:
    TreeNode(const fs::path& path, NodeType type);
    ~TreeNode() = default;

    // 获取节点路径
    const fs::path& get_path() const;
    
    // 获取节点名称
    std::string get_name() const;
    
    // 获取节点类型
    NodeType get_type() const;
    
    // 获取文件大小
    uintmax_t get_size() const;
    
    // 获取修改时间
    std::chrono::system_clock::time_point get_modified_time() const;
    
    // 添加子节点
    void add_child(std::shared_ptr<TreeNode> child);
    
    // 获取子节点列表
    const std::vector<std::shared_ptr<TreeNode>>& get_children() const;
    
    // 计算目录大小和项目数
    void calculate_directory_info();
    
    // 获取目录中的项目总数
    size_t get_item_count() const;

public:
    // 获取子节点列表
    std::vector<std::shared_ptr<TreeNode>>& get_children();

private:
    fs::path path_;                          // 节点路径
    NodeType type_;                          // 节点类型
    uintmax_t size_;                         // 文件大小或目录总大小
    std::chrono::system_clock::time_point modified_time_; // 修改时间
    std::vector<std::shared_ptr<TreeNode>> children_; // 子节点列表
    size_t item_count_;                      // 目录中的项目总数 (包括子目录)
};

// 目录树类
class DirectoryTree {
public:
    DirectoryTree(const fs::path& root_path);
    ~DirectoryTree() = default;

    // 获取根节点
    std::shared_ptr<TreeNode> get_root() const;
    
    // 构建目录树
    void build(const Config& config);

private:
    std::shared_ptr<TreeNode> root_; // 根节点

    // 递归构建目录树
    std::shared_ptr<TreeNode> build_recursive(const fs::path& path, int current_depth, const Config& config);
    
    // 检查是否应该跳过该路径
    bool should_skip(const fs::path& path, const Config& config) const;
    
    // 排序子节点
    void sort_children(std::vector<std::shared_ptr<TreeNode>>& children, const Config& config) const;
};

} // namespace tree_scope

#endif // DIRECTORY_TREE_HPP