#pragma once
#include "file_metadata.h"
#include <vector>
#include <memory>

namespace treescope {

class TreeNode {
public:
    using Ptr = std::shared_ptr<TreeNode>;
    
    TreeNode(const FileMetadata& metadata);
    
    // 获取节点元数据
    const FileMetadata& GetMetadata() const { return metadata_; }
    
    // 子节点管理
    void AddChild(TreeNode::Ptr child);
    const std::vector<TreeNode::Ptr>& GetChildren() const { return children_; }
    bool HasChildren() const { return !children_.empty(); }
    
    // 构建树结构
    void BuildTree(size_t max_depth, bool show_hidden, const std::vector<std::regex>& blacklist_patterns);
    
    // 排序子节点
    enum class SortBy { NAME, SIZE, MODIFIED_TIME };
    void SortChildren(SortBy sort_by, bool reverse = false);
    
    // 计算目录统计信息
    void CalculateDirectoryInfo(size_t max_depth);
    
private:
    FileMetadata metadata_;
    std::vector<TreeNode::Ptr> children_;
    
    // 检查文件是否应被过滤
    bool ShouldBeFiltered(bool show_hidden, const std::vector<std::regex>& blacklist_patterns) const;
    
    // 排序比较函数
    static bool CompareByName(const TreeNode::Ptr& a, const TreeNode::Ptr& b);
    static bool CompareBySize(const TreeNode::Ptr& a, const TreeNode::Ptr& b);
    static bool CompareByModifiedTime(const TreeNode::Ptr& a, const TreeNode::Ptr& b);
};

} // namespace treescope
