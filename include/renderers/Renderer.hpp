#ifndef RENDERER_HPP
#define RENDERER_HPP

#include <memory>
#include <string>
#include <vector>
#include "../DirectoryTree.hpp"
#include "../Config.hpp"

namespace tree_scope {

// 渲染器基类
class Renderer {
public:
    Renderer(const Config& config) : config_(config) {}
    virtual ~Renderer() = default;

    // 渲染目录树
    virtual void render(const std::shared_ptr<TreeNode>& root) = 0;
    
    // 获取渲染结果
    virtual std::string get_result() const = 0;

protected:
    const Config& config_; // 配置信息
};

// 渲染器工厂类
class RendererFactory {
public:
    RendererFactory() = default;
    ~RendererFactory() = default;

    // 创建渲染器
    static std::unique_ptr<Renderer> create_renderer(RenderType type, const Config& config);
};

} // namespace tree_scope

#endif // RENDERER_HPP