#include "renderer.h"
#include <iostream>
#include <iomanip>

namespace treescope {

// ConsoleRenderer实现
const std::string ConsoleRenderer::ResetColor = "\033[0m";

ConsoleRenderer::ConsoleRenderer(bool show_size, bool show_time)
    : show_size_(show_size), show_time_(show_time) {
}

void ConsoleRenderer::Render(const TreeNode::Ptr& root, std::ostream& out) {
    // 输出根目录
    out << GetColorCode(root->GetMetadata()) << root->GetMetadata().GetName() << ResetColor;
    
    if (show_size_) {
        out << " [" << root->GetMetadata().GetHumanReadableSize() << "]";
    }
    
    if (show_time_) {
        out << " (" << root->GetMetadata().GetFormattedTime() << ")";
    }
    
    out << std::endl;
    
    // 渲染子节点
    const auto& children = root->GetChildren();
    for (size_t i = 0; i < children.size(); ++i) {
        bool is_last = (i == children.size() - 1);
        RenderNode(children[i], "", is_last, out);
    }
}

void ConsoleRenderer::RenderNode(const TreeNode::Ptr& node, const std::string& prefix, bool is_last, std::ostream& out) {
    // 输出连接线
    out << prefix;
    
    if (is_last) {
        out << "└── ";
    } else {
        out << "├── ";
    }
    
    // 输出文件或目录名（带颜色）
    const auto& metadata = node->GetMetadata();
    out << GetColorCode(metadata) << metadata.GetName() << ResetColor;
    
    if (show_size_) {
        out << " [" << metadata.GetHumanReadableSize() << "]";
    }
    
    if (show_time_) {
        out << " (" << metadata.GetFormattedTime() << ")";
    }
    
    out << std::endl;
    
    // 准备下一级的前缀
    std::string new_prefix = prefix;
    if (is_last) {
        new_prefix += "    ";
    } else {
        new_prefix += "│   ";
    }
    
    // 递归渲染子节点
    const auto& children = node->GetChildren();
    for (size_t i = 0; i < children.size(); ++i) {
        bool child_is_last = (i == children.size() - 1);
        RenderNode(children[i], new_prefix, child_is_last, out);
    }
}

std::string ConsoleRenderer::GetColorCode(const FileMetadata& metadata) const {
    if (metadata.IsDirectory()) {
        return "\033[34m";
    } else if (metadata.IsExecutable()) {
        return "\033[32m";
    } else if (metadata.IsCompressed()) {
        return "\033[31m";
    } else {
        return "\033[37m";
    }
}

// MarkdownRenderer实现
MarkdownRenderer::MarkdownRenderer(bool show_size, bool show_time)
    : show_size_(show_size), show_time_(show_time) {
}

void MarkdownRenderer::Render(const TreeNode::Ptr& root, std::ostream& out) {
    out << "```" << std::endl;
    
    // 输出根目录
    out << root->GetMetadata().GetName();
    
    if (show_size_) {
        out << " [" << root->GetMetadata().GetHumanReadableSize() << "]";
    }
    
    if (show_time_) {
        out << " (" << root->GetMetadata().GetFormattedTime() << ")";
    }
    
    out << std::endl;
    
    // 渲染子节点
    const auto& children = root->GetChildren();
    for (size_t i = 0; i < children.size(); ++i) {
        bool is_last = (i == children.size() - 1);
        RenderNode(children[i], "", is_last, out);
    }
    
    out << "```" << std::endl;
}

void MarkdownRenderer::RenderNode(const TreeNode::Ptr& node, const std::string& prefix, bool is_last, std::ostream& out) {
    // 输出连接线
    out << prefix;
    
    if (is_last) {
        out << "└── ";
    } else {
        out << "├── ";
    }
    
    // 输出文件或目录名
    const auto& metadata = node->GetMetadata();
    out << metadata.GetName();
    
    if (show_size_) {
        out << " [" << metadata.GetHumanReadableSize() << "]";
    }
    
    if (show_time_) {
        out << " (" << metadata.GetFormattedTime() << ")";
    }
    
    out << std::endl;
    
    // 准备下一级的前缀
    std::string new_prefix = prefix;
    if (is_last) {
        new_prefix += "    ";
    } else {
        new_prefix += "│   ";
    }
    
    // 递归渲染子节点
    const auto& children = node->GetChildren();
    for (size_t i = 0; i < children.size(); ++i) {
        bool child_is_last = (i == children.size() - 1);
        RenderNode(children[i], new_prefix, child_is_last, out);
    }
}

// JsonRenderer实现
JsonRenderer::JsonRenderer(bool show_size, bool show_time)
    : show_size_(show_size), show_time_(show_time) {
}

void JsonRenderer::Render(const TreeNode::Ptr& root, std::ostream& out) {
    out << "{" << std::endl;
    RenderNode(root, out, 1);
    out << "}" << std::endl;
}

void JsonRenderer::RenderNode(const TreeNode::Ptr& node, std::ostream& out, int indent) {
    const auto& metadata = node->GetMetadata();
    const auto& children = node->GetChildren();
    
    std::string indent_str = GetIndent(indent);
    
    // 基本信息
    out << indent_str << '"' << metadata.GetName() << "": {" << std::endl;
    out << GetIndent(indent + 1) << '"' << "type" << "": "' << (metadata.IsDirectory() ? "directory" : "file") << '",' << std::endl;
    
    // 大小信息
    if (show_size_) {
        out << GetIndent(indent + 1) << '"' << "size" << "": " << metadata.GetSize() << ',' << std::endl;
        out << GetIndent(indent + 1) << '"' << "human_size" << "": "' << metadata.GetHumanReadableSize() << '",' << std::endl;
    }
    
    // 时间信息
    if (show_time_) {
        out << GetIndent(indent + 1) << '"' << "modified" << "": "' << metadata.GetFormattedTime() << '",' << std::endl;
    }
    
    // 路径信息
    out << GetIndent(indent + 1) << '"' << "path" << "": "' << metadata.GetPath().string() << '"';
    
    // 目录特定信息
    if (metadata.IsDirectory()) {
        out << ',' << std::endl;
        out << GetIndent(indent + 1) << '"' << "item_count" << "": " << metadata.GetItemCount();
        
        // 子节点
        if (!children.empty()) {
            out << ',' << std::endl;
            out << GetIndent(indent + 1) << '"' << "children" << "": {" << std::endl;
            
            for (size_t i = 0; i < children.size(); ++i) {
                RenderNode(children[i], out, indent + 2);
                if (i < children.size() - 1) {
                    out << ',' << std::endl;
                } else {
                    out << std::endl;
                }
            }
            
            out << GetIndent(indent + 1) << '}';
        }
    }
    
    out << std::endl << indent_str << '}';
}

std::string JsonRenderer::GetIndent(int indent) const {
    return std::string(indent * 4, ' ');
}

} // namespace treescope
