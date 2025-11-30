#include "file_metadata.h"
#include "tree_node.h"
#include "renderer.h"
#include <iostream>
#include <string>
#include <vector>
#include <regex>
#include <memory>
#include <fstream>

// 命令行参数解析
struct CommandLineOptions {
    std::string root_path = ".";
    size_t max_depth = 3;
    bool show_hidden = false;
    std::vector<std::string> blacklist_patterns = {
        "\\.git", "\\.svn", "\\.hg", 
        "node_modules", "__pycache__", "\\.DS_Store",
        "Thumbs.db", "\\.vscode", "\\.idea"
    };
    TreeNode::SortBy sort_by = TreeNode::SortBy::NAME;
    bool reverse_sort = false;
    bool show_size = true;
    bool show_time = false;
    std::string format = "console";
    std::string output_file = "";
};

void PrintHelp() {
    std::cout << "tree-scope - 跨平台磁盘目录树生成器\n";
    std::cout << "用法: tree-scope [选项] [路径]\n\n";
    std::cout << "选项:\n";
    std::cout << "  -d, --depth <深度>      设置最大递归深度 (默认: 3)\n";
    std::cout << "  -a, --all               显示隐藏文件和目录\n";
    std::cout << "  -b, --blacklist <模式>  添加黑名单模式 (可多次使用)\n";
    std::cout << "  -s, --sort <方式>       排序方式: name, size, time (默认: name)\n";
    std::cout << "  -r, --reverse           反向排序\n";
    std::cout << "  --no-size               不显示文件大小\n";
    std::cout << "  -t, --time              显示修改时间\n";
    std::cout << "  --format <格式>         输出格式: console, markdown, json (默认: console)\n";
    std::cout << "  -o, --output <文件>     输出到文件\n";
    std::cout << "  -h, --help              显示帮助信息\n\n";
    std::cout << "示例:\n";
    std::cout << "  tree-scope -d 2 -s size --format markdown > tree.md\n";
    std::cout << "  tree-scope -a -t /path/to/directory\n";
}

CommandLineOptions ParseCommandLine(int argc, char* argv[]) {
    CommandLineOptions options;
    
    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];
        
        if (arg == "-h" || arg == "--help") {
            PrintHelp();
            exit(0);
        } else if (arg == "-d" || arg == "--depth") {
            if (i + 1 < argc) {
                options.max_depth = std::stoul(argv[++i]);
            }
        } else if (arg == "-a" || arg == "--all") {
            options.show_hidden = true;
        } else if (arg == "-b" || arg == "--blacklist") {
            if (i + 1 < argc) {
                options.blacklist_patterns.push_back(argv[++i]);
            }
        } else if (arg == "-s" || arg == "--sort") {
            if (i + 1 < argc) {
                std::string sort_by = argv[++i];
                if (sort_by == "size") {
                    options.sort_by = TreeNode::SortBy::SIZE;
                } else if (sort_by == "time") {
                    options.sort_by = TreeNode::SortBy::MODIFIED_TIME;
                }
            }
        } else if (arg == "-r" || arg == "--reverse") {
            options.reverse_sort = true;
        } else if (arg == "--no-size") {
            options.show_size = false;
        } else if (arg == "-t" || arg == "--time") {
            options.show_time = true;
        } else if (arg == "--format") {
            if (i + 1 < argc) {
                options.format = argv[++i];
            }
        } else if (arg == "-o" || arg == "--output") {
            if (i + 1 < argc) {
                options.output_file = argv[++i];
            }
        } else if (arg[0] != '-') {
            // 未以-开头的参数视为路径
            options.root_path = arg;
        }
    }
    
    return options;
}

int main(int argc, char* argv[]) {
    try {
        // 解析命令行参数
        CommandLineOptions options = ParseCommandLine(argc, argv);
        
        // 验证根路径
        std::filesystem::path root_path = std::filesystem::absolute(options.root_path);
        if (!std::filesystem::exists(root_path)) {
            std::cerr << "错误: 路径不存在: " << options.root_path << std::endl;
            return 1;
        }
        
        // 编译黑名单正则表达式
        std::vector<std::regex> blacklist_regex;
        for (const auto& pattern : options.blacklist_patterns) {
            try {
                blacklist_regex.emplace_back(pattern, std::regex::optimize);
            } catch (const std::regex_error&) {
                std::cerr << "警告: 忽略无效的正则表达式模式: " << pattern << std::endl;
            }
        }
        
        // 创建根节点并构建树
        FileMetadata root_metadata(root_path);
        auto root_node = std::make_shared<TreeNode>(root_metadata);
        
        std::cout << "正在扫描: " << root_path << " (最大深度: " << options.max_depth << ")..." << std::endl;
        root_node->BuildTree(options.max_depth, options.show_hidden, blacklist_regex);
        
        // 排序节点
        root_node->SortChildren(options.sort_by, options.reverse_sort);
        
        // 计算目录大小和统计信息
        root_node->CalculateDirectoryInfo(options.max_depth);
        
        // 创建渲染器
        std::unique_ptr<IRenderer> renderer;
        if (options.format == "markdown") {
            renderer = std::make_unique<MarkdownRenderer>(options.show_size, options.show_time);
        } else if (options.format == "json") {
            renderer = std::make_unique<JsonRenderer>(options.show_size, options.show_time);
        } else {
            renderer = std::make_unique<ConsoleRenderer>(options.show_size, options.show_time);
        }
        
        // 输出结果
        if (!options.output_file.empty()) {
            std::ofstream output_file(options.output_file);
            if (!output_file) {
                std::cerr << "错误: 无法打开输出文件: " << options.output_file << std::endl;
                return 1;
            }
            renderer->Render(root_node, output_file);
            std::cout << "目录树已保存到: " << options.output_file << std::endl;
        } else {
            renderer->Render(root_node, std::cout);
        }
        
        // 显示统计信息
        std::cout << "\n统计信息:" << std::endl;
        std::cout << "  项目总数: " << root_node->GetMetadata().GetItemCount() << std::endl;
        std::cout << "  总大小: " << root_node->GetMetadata().GetHumanReadableSize() << std::endl;
        
    } catch (const std::exception& e) {
        std::cerr << "错误: " << e.what() << std::endl;
        return 1;
    }
    
    return 0;
}
