#include "tree_node.h"
#include <regex>

namespace treescope {

TreeNode::TreeNode(const FileMetadata& metadata) : metadata_(metadata) {
}

void TreeNode::AddChild(TreeNode::Ptr child) {
    children_.push_back(child);
}

void TreeNode::BuildTree(size_t max_depth, bool show_hidden, const std::vector<std::regex>& blacklist_patterns) {
    if (!metadata_.IsDirectory() || max_depth == 0) {
        return;
    }
    
    try {
        for (const auto& entry : std::filesystem::directory_iterator(metadata_.GetPath())) {
            try {
                FileMetadata child_metadata(entry.path());
                
                // 应用过滤规则
                if (ShouldBeFiltered(show_hidden, blacklist_patterns)) {
                    continue;
                }
                
                auto child_node = std::make_shared<TreeNode>(child_metadata);
                children_.push_back(child_node);
                
                // 递归构建子树
                if (child_metadata.IsDirectory() && max_depth > 1) {
                    child_node->BuildTree(max_depth - 1, show_hidden, blacklist_patterns);
                }
            } catch (const std::filesystem::filesystem_error&) {
                // 忽略无法访问的文件或目录
            }
        }
    } catch (const std::filesystem::filesystem_error&) {
        // 忽略无法访问的目录
    }
}

void TreeNode::SortChildren(SortBy sort_by, bool reverse) {
    using CompareFunc = bool(*)(const TreeNode::Ptr&, const TreeNode::Ptr&);
    CompareFunc comparator = nullptr;
    
    switch (sort_by) {
        case SortBy::NAME:
            comparator = &CompareByName;
            break;
        case SortBy::SIZE:
            comparator = &CompareBySize;
            break;
        case SortBy::MODIFIED_TIME:
            comparator = &CompareByModifiedTime;
            break;
    }
    
    if (comparator) {
        std::sort(children_.begin(), children_.end(), [comparator, reverse](const auto& a, const auto& b) {
            bool result = comparator(a, b);
            return reverse ? !result : result;
        });
    }
    
    // 递归排序子节点
    for (auto& child : children_) {
        if (child->HasChildren()) {
            child->SortChildren(sort_by, reverse);
        }
    }
}

void TreeNode::CalculateDirectoryInfo(size_t max_depth) {
    metadata_.CalculateDirectoryInfo(max_depth);
    
    // 递归计算所有子节点的目录信息
    for (auto& child : children_) {
        if (child->GetMetadata().IsDirectory()) {
            child->CalculateDirectoryInfo(max_depth);
        }
    }
}

bool TreeNode::ShouldBeFiltered(bool show_hidden, const std::vector<std::regex>& blacklist_patterns) const {
    // 处理隐藏文件
    if (!show_hidden && metadata_.IsHidden()) {
        return true;
    }
    
    // 应用黑名单过滤
    const std::string path_str = metadata_.GetPath().string();
    const std::string name = metadata_.GetName();
    
    for (const auto& pattern : blacklist_patterns) {
        if (std::regex_search(path_str, pattern) || std::regex_search(name, pattern)) {
            return true;
        }
    }
    
    return false;
}

bool TreeNode::CompareByName(const TreeNode::Ptr& a, const TreeNode::Ptr& b) {
    // 目录优先
    if (a->GetMetadata().IsDirectory() && !b->GetMetadata().IsDirectory()) {
        return true;
    }
    if (!a->GetMetadata().IsDirectory() && b->GetMetadata().IsDirectory()) {
        return false;
    }
    
    // 按名称排序
    return a->GetMetadata().GetName() < b->GetMetadata().GetName();
}

bool TreeNode::CompareBySize(const TreeNode::Ptr& a, const TreeNode::Ptr& b) {
    // 目录优先
    if (a->GetMetadata().IsDirectory() && !b->GetMetadata().IsDirectory()) {
        return true;
    }
    if (!a->GetMetadata().IsDirectory() && b->GetMetadata().IsDirectory()) {
        return false;
    }
    
    // 按大小排序
    return a->GetMetadata().GetSize() < b->GetMetadata().GetSize();
}

bool TreeNode::CompareByModifiedTime(const TreeNode::Ptr& a, const TreeNode::Ptr& b) {
    // 目录优先
    if (a->GetMetadata().IsDirectory() && !b->GetMetadata().IsDirectory()) {
        return true;
    }
    if (!a->GetMetadata().IsDirectory() && b->GetMetadata().IsDirectory()) {
        return false;
    }
    
    // 按修改时间排序
    return a->GetMetadata().GetLastModifiedTime() < b->GetMetadata().GetLastModifiedTime();
}

} // namespace treescope
