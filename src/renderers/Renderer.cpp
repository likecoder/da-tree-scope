#include "../../include/renderers/Renderer.hpp"
#include "../../include/renderers/ConsoleRenderer.hpp"
#include "../../include/renderers/MarkdownRenderer.hpp"
#include "../../include/renderers/JsonRenderer.hpp"

namespace tree_scope {

std::unique_ptr<Renderer> RendererFactory::create_renderer(RenderType type, const Config& config) {
    switch (type) {
        case RenderType::CONSOLE:
            return std::make_unique<ConsoleRenderer>(config);
        case RenderType::MARKDOWN:
            return std::make_unique<MarkdownRenderer>(config);
        case RenderType::JSON:
            return std::make_unique<JsonRenderer>(config);
        default:
            return std::make_unique<ConsoleRenderer>(config);
    }
}

} // namespace tree_scope