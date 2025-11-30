#include "../../include/renderers/ConsoleRenderer.hpp"
#include "../../include/utils/FileUtils.hpp"
#include "../../include/utils/SizeFormatter.hpp"
#include <iostream>
#include <vector>

namespace tree_scope {

ConsoleRenderer::ConsoleRenderer(const Config& config)
    : Renderer(config)
{
}

void ConsoleRenderer::render(const std::shared_ptr<TreeNode>& root) {
    if (!root) {
        return;
    }

    result_.clear();

    // 渲染根节点
    result_ += root->get_name();
    if (root->get_type() == NodeType::DIRECTORY) {
        result_ += "/";
    }
    result_ += " (" + SizeFormatter::format(root->get_size()) + ")";
    result_ += "\n";

    // 渲染子节点
    const auto& children = root->get_children();
    for (size_t i = 0; i < children.size(); ++i) {
        std::vector<bool> parent_last;
        render_node(children[i], 1, parent_last, i == children.size() - 1);
    }
}

std::string ConsoleRenderer::get_result() const {
    return result_;
}

ConsoleRenderer::Color ConsoleRenderer::get_file_color(const std::shared_ptr<TreeNode>& node) const {
    if (node->get_type() == NodeType::DIRECTORY) {
        return Color::BLUE;
    } else if (FileUtils::is_executable(node->get_path())) {
        return Color::GREEN;
    } else if (FileUtils::is_archive(node->get_path())) {
        return Color::RED;
    } else if (FileUtils::is_text_file(node->get_path())) {
        return Color::WHITE;
    } else {
        return Color::YELLOW;
    }
}

std::string ConsoleRenderer::color_code(Color color) const {
    switch (color) {
        case Color::RESET:
            return "\033[0m";
        case Color::RED:
            return "\033[31m";
        case Color::GREEN:
            return "\033[32m";
        case Color::YELLOW:
            return "\033[33m";
        case Color::BLUE:
            return "\033[34m";
        case Color::MAGENTA:
            return "\033[35m";
        case Color::CYAN:
            return "\033[36m";
        case Color::WHITE:
            return "\033[37m";
        default:
            return "\033[0m";
    }
}

void ConsoleRenderer::render_node(const std::shared_ptr<TreeNode>& node, int depth, const std::vector<bool>& parent_last, bool is_last) {
    if (!node) {
        return;
    }

    // 生成连接线
    std::string connectors = generate_connectors(parent_last, is_last);

    // 生成颜色代码
    Color color = get_file_color(node);
    std::string color_start = color_code(color);
    std::string color_end = color_code(Color::RESET);

    // 渲染节点名称
    result_ += connectors;
    result_ += color_start;
    result_ += node->get_name();
    if (node->get_type() == NodeType::DIRECTORY) {
        result_ += "/";
    }
    result_ += color_end;

    // 渲染文件大小
    result_ += " (" + SizeFormatter::format(node->get_size()) + ")";

    // 渲染目录项目数
    if (node->get_type() == NodeType::DIRECTORY) {
        result_ += " [" + std::to_string(node->get_item_count()) + " items]";
    }

    result_ += "\n";

    // 渲染子节点
    const auto& children = node->get_children();
    if (!children.empty()) {
        std::vector<bool> new_parent_last = parent_last;
        new_parent_last.push_back(is_last);

        for (size_t i = 0; i < children.size(); ++i) {
            render_node(children[i], depth + 1, new_parent_last, i == children.size() - 1);
        }
    }
}

std::string ConsoleRenderer::generate_connectors(const std::vector<bool>& parent_last, bool is_last) const {
    std::string connectors;

    for (bool last : parent_last) {
        if (last) {
            connectors += "    ";
        } else {
            connectors += "│   ";
        }
    }

    if (parent_last.empty()) {
        connectors += "└── ";
    } else if (is_last) {
        connectors += "└── ";
    } else {
        connectors += "├── ";
    }

    return connectors;
}

std::string ConsoleRenderer::format_size(uintmax_t size) const {
    return SizeFormatter::format(size);
}

} // namespace tree_scope