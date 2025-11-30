#include "../../include/renderers/MarkdownRenderer.hpp"
#include "../../include/utils/FileUtils.hpp"
#include "../../include/utils/SizeFormatter.hpp"
#include <iostream>
#include <vector>

namespace tree_scope {

MarkdownRenderer::MarkdownRenderer(const Config& config)
    : Renderer(config)
{
}

void MarkdownRenderer::render(const std::shared_ptr<TreeNode>& root) {
    if (!root) {
        return;
    }

    result_.clear();

    // 渲染标题
    result_ += "# Directory Tree: " + root->get_name() + "\n\n";

    // 渲染根节点
    result_ += "- " + get_file_icon(root) + " " + root->get_name();
    if (root->get_type() == NodeType::DIRECTORY) {
        result_ += "/";
    }
    result_ += " (" + SizeFormatter::format(root->get_size()) + ")";
    if (root->get_type() == NodeType::DIRECTORY) {
        result_ += " [" + std::to_string(root->get_item_count()) + " items]";
    }
    result_ += "\n";

    // 渲染子节点
    const auto& children = root->get_children();
    for (size_t i = 0; i < children.size(); ++i) {
        render_node(children[i], 1, i == children.size() - 1);
    }
}

std::string MarkdownRenderer::get_result() const {
    return result_;
}

void MarkdownRenderer::render_node(const std::shared_ptr<TreeNode>& node, int depth, bool is_last) {
    if (!node) {
        return;
    }

    // 生成缩进
    std::string indent = generate_indent(depth);

    // 渲染节点
    result_ += indent + "- " + get_file_icon(node) + " " + node->get_name();
    if (node->get_type() == NodeType::DIRECTORY) {
        result_ += "/";
    }
    result_ += " (" + SizeFormatter::format(node->get_size()) + ")";
    if (node->get_type() == NodeType::DIRECTORY) {
        result_ += " [" + std::to_string(node->get_item_count()) + " items]";
    }
    result_ += "\n";

    // 渲染子节点
    const auto& children = node->get_children();
    if (!children.empty()) {
        for (size_t i = 0; i < children.size(); ++i) {
            render_node(children[i], depth + 1, i == children.size() - 1);
        }
    }
}

std::string MarkdownRenderer::generate_indent(int depth) const {
    std::string indent;
    for (int i = 0; i < depth; ++i) {
        indent += "    ";
    }
    return indent;
}

std::string MarkdownRenderer::format_size(uintmax_t size) const {
    return SizeFormatter::format(size);
}

std::string MarkdownRenderer::get_file_icon(const std::shared_ptr<TreeNode>& node) const {
    if (node->get_type() == NodeType::DIRECTORY) {
        return "📁";
    } else if (FileUtils::is_executable(node->get_path())) {
        return "⚡";
    } else if (FileUtils::is_archive(node->get_path())) {
        return "🗜️";
    } else if (FileUtils::is_text_file(node->get_path())) {
        return "📄";
    } else {
        return "📑";
    }
}

} // namespace tree_scope