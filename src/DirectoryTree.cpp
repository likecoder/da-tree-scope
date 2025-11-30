#include "../include/DirectoryTree.hpp"
#include "../include/FileSystemWalker.hpp"
#include "../include/utils/FileUtils.hpp"
#include <algorithm>
#include <iostream>

namespace tree_scope {

TreeNode::TreeNode(const fs::path& path, NodeType type)
    : path_(path),
      type_(type),
      size_(0),
      item_count_(0)
{
    try {
        if (type_ == NodeType::FILE) {
            size_ = fs::file_size(path_);
        } else {
            size_ = 0;
        }
        modified_time_ = FileUtils::get_file_modified_time(path_);
    } catch (const fs::filesystem_error& e) {
        // 如果获取文件信息失败，使用默认值
        size_ = 0;
    }
}

const fs::path& TreeNode::get_path() const {
    return path_;
}

std::string TreeNode::get_name() const {
    return path_.filename().string();
}

NodeType TreeNode::get_type() const {
    return type_;
}

uintmax_t TreeNode::get_size() const {
    return size_;
}

std::chrono::system_clock::time_point TreeNode::get_modified_time() const {
    return modified_time_;
}

void TreeNode::add_child(std::shared_ptr<TreeNode> child) {
    children_.push_back(child);
}

const std::vector<std::shared_ptr<TreeNode>>& TreeNode::get_children() const {
    return children_;
}

std::vector<std::shared_ptr<TreeNode>>& TreeNode::get_children() {
    return children_;
}

void TreeNode::calculate_directory_info() {
    if (type_ != NodeType::DIRECTORY) {
        return;
    }

    size_ = 0;
    item_count_ = 0;

    for (const auto& child : children_) {
        if (child->get_type() == NodeType::FILE) {
            size_ += child->get_size();
            item_count_++;
        } else {
            // 递归计算子目录的信息
            child->calculate_directory_info();
            size_ += child->get_size();
            item_count_ += child->get_item_count() + 1; // +1 表示子目录本身
        }
    }
}

size_t TreeNode::get_item_count() const {
    return item_count_;
}

DirectoryTree::DirectoryTree(const fs::path& root_path)
    : root_(std::make_shared<TreeNode>(root_path, NodeType::DIRECTORY))
{
}

std::shared_ptr<TreeNode> DirectoryTree::get_root() const {
    return root_;
}

void DirectoryTree::build(const Config& config) {
    root_ = build_recursive(config.root_path, 0, config);
    if (root_) {
        root_->calculate_directory_info();
    }
}

std::shared_ptr<TreeNode> DirectoryTree::build_recursive(const fs::path& path, int current_depth, const Config& config) {
    // 检查是否超过最大深度
    if (config.max_depth >= 0 && current_depth > config.max_depth) {
        return nullptr;
    }

    // 检查是否应该跳过该路径
    if (should_skip(path, config)) {
        return nullptr;
    }

    std::shared_ptr<TreeNode> node = nullptr;

    try {
        if (fs::is_directory(path)) {
            node = std::make_shared<TreeNode>(path, NodeType::DIRECTORY);

            FileSystemWalker walker;
            std::vector<fs::path> entries = walker.get_entries(path, config);

            for (const auto& entry : entries) {
                std::shared_ptr<TreeNode> child = build_recursive(entry, current_depth + 1, config);
                if (child) {
                    node->add_child(child);
                }
            }

            // 排序子节点
            sort_children(node->get_children(), config);
        } else if (fs::is_regular_file(path)) {
            node = std::make_shared<TreeNode>(path, NodeType::FILE);
        }
    } catch (const fs::filesystem_error& e) {
        // 如果访问路径失败，跳过该节点
        std::cerr << "Warning: Failed to access " << path << ": " << e.what() << std::endl;
    }

    return node;
}

bool DirectoryTree::should_skip(const fs::path& path, const Config& config) const {
    FileSystemWalker walker;

    // 检查是否为隐藏文件或目录
    if (!config.show_hidden && walker.is_hidden(path)) {
        return true;
    }

    // 检查是否在黑名单中
    if (walker.is_blacklisted(path, config.blacklist)) {
        return true;
    }

    return false;
}

void DirectoryTree::sort_children(std::vector<std::shared_ptr<TreeNode>>& children, const Config& config) const {
    switch (config.sort_type) {
        case SortType::NAME:
            std::sort(children.begin(), children.end(), [](const std::shared_ptr<TreeNode>& a, const std::shared_ptr<TreeNode>& b) {
                // 目录排在前面
                if (a->get_type() != b->get_type()) {
                    return a->get_type() == NodeType::DIRECTORY;
                }
                // 按名称排序
                return a->get_name() < b->get_name();
            });
            break;

        case SortType::SIZE:
            std::sort(children.begin(), children.end(), [](const std::shared_ptr<TreeNode>& a, const std::shared_ptr<TreeNode>& b) {
                // 目录排在前面
                if (a->get_type() != b->get_type()) {
                    return a->get_type() == NodeType::DIRECTORY;
                }
                // 按大小排序
                return a->get_size() > b->get_size();
            });
            break;

        case SortType::MODIFIED:
            std::sort(children.begin(), children.end(), [](const std::shared_ptr<TreeNode>& a, const std::shared_ptr<TreeNode>& b) {
                // 目录排在前面
                if (a->get_type() != b->get_type()) {
                    return a->get_type() == NodeType::DIRECTORY;
                }
                // 按修改时间排序
                return a->get_modified_time() > b->get_modified_time();
            });
            break;
    }
}

} // namespace tree_scope