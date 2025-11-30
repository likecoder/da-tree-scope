#ifndef JSON_RENDERER_HPP
#define JSON_RENDERER_HPP

#include "Renderer.hpp"
#include <string>
#include <vector>

namespace tree_scope {

// JSON渲染器类
class JsonRenderer : public Renderer {
public:
    JsonRenderer(const Config& config);
    ~JsonRenderer() = default;

    // 渲染目录树
    void render(const std::shared_ptr<TreeNode>& root) override;
    
    // 获取渲染结果
    std::string get_result() const override;

private:
    std::string result_; // 渲染结果

    // 递归渲染节点
    void render_node(const std::shared_ptr<TreeNode>& node, int depth);
    
    // 生成缩进
    std::string generate_indent(int depth) const;
    
    // 格式化JSON字符串
    std::string escape_json(const std::string& s) const;
    
    // 格式化时间
    std::string format_time(const std::chrono::system_clock::time_point& time) const;
};

} // namespace tree_scope

#endif // JSON_RENDERER_HPP