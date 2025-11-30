#include "../../include/renderers/JsonRenderer.hpp"
#include "../../include/utils/StringUtils.hpp"
#include "../../include/utils/SizeFormatter.hpp"
#include <iostream>
#include <vector>
#include <ctime>
#include <iomanip>

namespace tree_scope {

JsonRenderer::JsonRenderer(const Config& config)
    : Renderer(config)
{
}

void JsonRenderer::render(const std::shared_ptr<TreeNode>& root) {
    if (!root) {
        return;
    }

    result_.clear();

    // 渲染JSON对象开始
    result_ += "{\n";

    // 渲染根节点信息
    result_ += generate_indent(1) + "\"path\": \"" + escape_json(root->get_path().string()) + "\",\n";
    result_ += generate_indent(1) + "\"name\": \"" + escape_json(root->get_name()) + "\",\n";
    result_ += generate_indent(1) + "\"type\": \"" + (root->get_type() == NodeType::DIRECTORY ? "directory" : "file") + "\",\n";
    result_ += generate_indent(1) + "\"size\": " + std::to_string(root->get_size()) + ",\n";
    result_ += generate_indent(1) + "\"size_human\": \"" + SizeFormatter::format(root->get_size()) + "\",\n";
    result_ += generate_indent(1) + "\"modified_time\": \"" + escape_json(format_time(root->get_modified_time())) + "\",\n";
    
    if (root->get_type() == NodeType::DIRECTORY) {
        result_ += generate_indent(1) + "\"item_count\": " + std::to_string(root->get_item_count()) + ",\n";
    }

    // 渲染子节点
    const auto& children = root->get_children();
    result_ += generate_indent(1) + "\"children\": [\n";

    for (size_t i = 0; i < children.size(); ++i) {
        render_node(children[i], 2);
        if (i != children.size() - 1) {
            result_ += ",";
        }
        result_ += "\n";
    }

    result_ += generate_indent(1) + "]\n";

    // 渲染JSON对象结束
    result_ += "}\n";
}

std::string JsonRenderer::get_result() const {
    return result_;
}

void JsonRenderer::render_node(const std::shared_ptr<TreeNode>& node, int depth) {
    if (!node) {
        return;
    }

    // 渲染节点开始
    result_ += generate_indent(depth) + "{\n";

    // 渲染节点信息
    result_ += generate_indent(depth + 1) + "\"path\": \"" + escape_json(node->get_path().string()) + "\",\n";
    result_ += generate_indent(depth + 1) + "\"name\": \"" + escape_json(node->get_name()) + "\",\n";
    result_ += generate_indent(depth + 1) + "\"type\": \"" + (node->get_type() == NodeType::DIRECTORY ? "directory" : "file") + "\",\n";
    result_ += generate_indent(depth + 1) + "\"size\": " + std::to_string(node->get_size()) + ",\n";
    result_ += generate_indent(depth + 1) + "\"size_human\": \"" + SizeFormatter::format(node->get_size()) + "\",\n";
    result_ += generate_indent(depth + 1) + "\"modified_time\": \"" + escape_json(format_time(node->get_modified_time())) + "\"";

    if (node->get_type() == NodeType::DIRECTORY) {
        result_ += ",\n";
        result_ += generate_indent(depth + 1) + "\"item_count\": " + std::to_string(node->get_item_count());
    }

    // 渲染子节点
    const auto& children = node->get_children();
    if (!children.empty()) {
        result_ += ",\n";
        result_ += generate_indent(depth + 1) + "\"children\": [\n";

        for (size_t i = 0; i < children.size(); ++i) {
            render_node(children[i], depth + 2);
            if (i != children.size() - 1) {
                result_ += ",";
            }
            result_ += "\n";
        }

        result_ += generate_indent(depth + 1) + "]";
    }

    // 渲染节点结束
    result_ += "\n" + generate_indent(depth) + "}";
}

std::string JsonRenderer::generate_indent(int depth) const {
    std::string indent;
    for (int i = 0; i < depth; ++i) {
        indent += "    ";
    }
    return indent;
}

std::string JsonRenderer::escape_json(const std::string& s) const {
    return StringUtils::escape_json(s);
}

std::string JsonRenderer::format_time(const std::chrono::system_clock::time_point& time) const {
    std::time_t t = std::chrono::system_clock::to_time_t(time);
    std::tm tm = *std::localtime(&t);
    
    std::stringstream ss;
    ss << std::put_time(&tm, "%Y-%m-%d %H:%M:%S");
    
    return ss.str();
}

} // namespace tree_scope