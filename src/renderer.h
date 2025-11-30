#pragma once
#include "tree_node.h"
#include <string>
#include <ostream>

namespace treescope {

// 渲染器接口，使用策略模式
class IRenderer {
public:
    virtual ~IRenderer() = default;
    virtual void Render(const TreeNode::Ptr& root, std::ostream& out) = 0;
};

// 控制台渲染器 - 显示彩色树形图
class ConsoleRenderer : public IRenderer {
public:
    ConsoleRenderer(bool show_size = true, bool show_time = false);
    void Render(const TreeNode::Ptr& root, std::ostream& out) override;
    
private:
    bool show_size_;
    bool show_time_;
    
    // 渲染节点
    void RenderNode(const TreeNode::Ptr& node, const std::string& prefix, bool is_last, std::ostream& out);
    
    // 获取文件类型对应的颜色
    std::string GetColorCode(const FileMetadata& metadata) const;
    
    // 重置颜色
    static const std::string ResetColor;
};

// Markdown渲染器 - 输出Markdown代码块
class MarkdownRenderer : public IRenderer {
public:
    MarkdownRenderer(bool show_size = true, bool show_time = false);
    void Render(const TreeNode::Ptr& root, std::ostream& out) override;
    
private:
    bool show_size_;
    bool show_time_;
    
    void RenderNode(const TreeNode::Ptr& node, const std::string& prefix, bool is_last, std::ostream& out);
};

// JSON渲染器 - 输出JSON格式
class JsonRenderer : public IRenderer {
public:
    JsonRenderer(bool show_size = true, bool show_time = false);
    void Render(const TreeNode::Ptr& root, std::ostream& out) override;
    
private:
    bool show_size_;
    bool show_time_;
    
    void RenderNode(const TreeNode::Ptr& node, std::ostream& out, int indent = 0);
    
    std::string GetIndent(int indent) const;
};

} // namespace treescope
