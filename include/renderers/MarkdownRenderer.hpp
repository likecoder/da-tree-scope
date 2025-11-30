#ifndef MARKDOWN_RENDERER_HPP
#define MARKDOWN_RENDERER_HPP

#include "Renderer.hpp"
#include <string>
#include <vector>

namespace tree_scope {

// Markdown渲染器类
class MarkdownRenderer : public Renderer {
public:
    MarkdownRenderer(const Config& config);
    ~MarkdownRenderer() = default;

    // 渲染目录树
    void render(const std::shared_ptr<TreeNode>& root) override;
    
    // 获取渲染结果
    std::string get_result() const override;

private:
    std::string result_; // 渲染结果

    // 递归渲染节点
    void render_node(const std::shared_ptr<TreeNode>& node, int depth, bool is_last);
    
    // 生成缩进
    std::string generate_indent(int depth) const;
    
    // 格式化文件大小
    std::string format_size(uintmax_t size) const;
    
    // 获取文件图标
    std::string get_file_icon(const std::shared_ptr<TreeNode>& node) const;
};

} // namespace tree_scope

#endif // MARKDOWN_RENDERER_HPP