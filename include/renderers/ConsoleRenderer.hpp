#ifndef CONSOLE_RENDERER_HPP
#define CONSOLE_RENDERER_HPP

#include "Renderer.hpp"
#include <string>
#include <vector>

namespace tree_scope {

// 控制台渲染器类
class ConsoleRenderer : public Renderer {
public:
    ConsoleRenderer(const Config& config);
    ~ConsoleRenderer() = default;

    // 渲染目录树
    void render(const std::shared_ptr<TreeNode>& root) override;
    
    // 获取渲染结果
    std::string get_result() const override;

private:
    std::string result_; // 渲染结果

    // ANSI颜色代码
    enum class Color {
        RESET,        // 重置颜色
        RED,          // 红色
        GREEN,        // 绿色
        YELLOW,       // 黄色
        BLUE,         // 蓝色
        MAGENTA,      // 品红色
        CYAN,         // 青色
        WHITE         // 白色
    };

    // 获取文件类型对应的颜色
    Color get_file_color(const std::shared_ptr<TreeNode>& node) const;
    
    // 生成颜色代码
    std::string color_code(Color color) const;
    
    // 递归渲染节点
    void render_node(const std::shared_ptr<TreeNode>& node, int depth, const std::vector<bool>& parent_last, bool is_last);
    
    // 生成连接线
    std::string generate_connectors(const std::vector<bool>& parent_last, bool is_last) const;
    
    // 格式化文件大小
    std::string format_size(uintmax_t size) const;
};

} // namespace tree_scope

#endif // CONSOLE_RENDERER_HPP