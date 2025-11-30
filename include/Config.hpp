#ifndef CONFIG_HPP
#define CONFIG_HPP

#include <string>
#include <vector>
#include <functional>
#include <chrono>

namespace tree_scope {

// 排序类型
enum class SortType {
    NAME,       // 按名称排序
    SIZE,       // 按大小排序
    MODIFIED    // 按修改时间排序
};

// 渲染类型
enum class RenderType {
    CONSOLE,    // 控制台输出
    MARKDOWN,   // Markdown格式
    JSON        // JSON格式
};

// 配置类
class Config {
public:
    Config() : 
        root_path("."),
        max_depth(-1),
        show_hidden(false),
        sort_type(SortType::NAME),
        render_type(RenderType::CONSOLE),
        output_file("")
    {
        // 默认黑名单
        blacklist = {
            ".git",
            ".svn",
            ".hg",
            "node_modules",
            "__pycache__",
            ".DS_Store",
            "Thumbs.db"
        };
    }

    std::string root_path;          // 根目录路径
    int max_depth;                   // 最大递归深度 (-1 表示无限制)
    bool show_hidden;                // 是否显示隐藏文件
    std::vector<std::string> blacklist; // 黑名单
    SortType sort_type;              // 排序类型
    RenderType render_type;          // 渲染类型
    std::string output_file;         // 输出文件路径 (为空则输出到控制台)
};

} // namespace tree_scope

#endif // CONFIG_HPP