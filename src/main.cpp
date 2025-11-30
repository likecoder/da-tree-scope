#include "../include/DirectoryTree.hpp"
#include "../include/Config.hpp"
#include "../include/renderers/Renderer.hpp"
#include <iostream>
#include <string>
#include <vector>
#include <filesystem>
#include <fstream>
#include <getopt.h>

namespace tree_scope {
namespace fs = std::filesystem;

// 显示帮助信息
void show_help(const std::string& program_name) {
    std::cout << "Usage: " << program_name << " [OPTIONS] [ROOT_PATH]\n";
    std::cout << "Generate a directory tree with various output formats.\n\n";
    std::cout << "Options:\n";
    std::cout << "  -d, --depth N          Set maximum recursion depth (default: unlimited)\n";
    std::cout << "  -s, --sort TYPE        Sort items by name, size, or modified time (default: name)\n";
    std::cout << "  -f, --format TYPE      Output format: console, markdown, json (default: console)\n";
    std::cout << "  -o, --output FILE      Write output to file instead of console\n";
    std::cout << "  -H, --show-hidden      Show hidden files and directories\n";
    std::cout << "  -b, --blacklist ITEM  Add item to blacklist (can be used multiple times)\n";
    std::cout << "  -h, --help             Show this help message and exit\n";
    std::cout << "  -v, --version          Show version information and exit\n\n";
    std::cout << "Sort types:\n";
    std::cout << "  name                    Sort by item name\n";
    std::cout << "  size                    Sort by item size (largest first)\n";
    std::cout << "  modified                Sort by last modified time (newest first)\n\n";
    std::cout << "Output formats:\n";
    std::cout << "  console                 Colored console output with tree structure\n";
    std::cout << "  markdown                Markdown list with icons and file information\n";
    std::cout << "  json                    JSON object with detailed file information\n\n";
    std::cout << "Examples:\n";
    std::cout << "  " << program_name << " ~/Documents\n";
    std::cout << "  " << program_name << " -d 2 -s size ~/Downloads\n";
    std::cout << "  " << program_name << " -f markdown -o tree.md ~/Projects\n";
    std::cout << "  " << program_name << " -b node_modules -b __pycache__ ~/Code\n\n";
    std::cout << "Version: 1.0.0\n";
}

// 显示版本信息
void show_version() {
    std::cout << "tree-scope 1.0.0\n";
    std::cout << "Cross-platform disk directory tree generator\n";
    std::cout << "Copyright (C) 2024\n";
}

// 解析命令行参数
Config parse_args(int argc, char* argv[]) {
    Config config;

    // 命令行选项
    const struct option long_options[] = {
        {"depth", required_argument, nullptr, 'd'},
        {"sort", required_argument, nullptr, 's'},
        {"format", required_argument, nullptr, 'f'},
        {"output", required_argument, nullptr, 'o'},
        {"show-hidden", no_argument, nullptr, 'H'},
        {"blacklist", required_argument, nullptr, 'b'},
        {"help", no_argument, nullptr, 'h'},
        {"version", no_argument, nullptr, 'v'},
        {nullptr, 0, nullptr, 0}
    };

    int opt;
    int option_index = 0;

    while ((opt = getopt_long(argc, argv, "d:s:f:o:Hb:hv", long_options, &option_index)) != -1) {
        switch (opt) {
            case 'd':
                config.max_depth = std::stoi(optarg);
                break;

            case 's':
                if (std::string(optarg) == "name") {
                    config.sort_type = SortType::NAME;
                } else if (std::string(optarg) == "size") {
                    config.sort_type = SortType::SIZE;
                } else if (std::string(optarg) == "modified") {
                    config.sort_type = SortType::MODIFIED;
                } else {
                    std::cerr << "Error: Invalid sort type '" << optarg << "'\n";
                    std::cerr << "Use 'name', 'size', or 'modified'\n";
                    exit(EXIT_FAILURE);
                }
                break;

            case 'f':
                if (std::string(optarg) == "console") {
                    config.render_type = RenderType::CONSOLE;
                } else if (std::string(optarg) == "markdown") {
                    config.render_type = RenderType::MARKDOWN;
                } else if (std::string(optarg) == "json") {
                    config.render_type = RenderType::JSON;
                } else {
                    std::cerr << "Error: Invalid output format '" << optarg << "'\n";
                    std::cerr << "Use 'console', 'markdown', or 'json'\n";
                    exit(EXIT_FAILURE);
                }
                break;

            case 'o':
                config.output_file = optarg;
                break;

            case 'H':
                config.show_hidden = true;
                break;

            case 'b':
                config.blacklist.push_back(optarg);
                break;

            case 'h':
                show_help(argv[0]);
                exit(EXIT_SUCCESS);

            case 'v':
                show_version();
                exit(EXIT_SUCCESS);

            default:
                show_help(argv[0]);
                exit(EXIT_FAILURE);
        }
    }

    // 处理位置参数（根目录路径）
    if (optind < argc) {
        config.root_path = argv[optind];
    } else {
        config.root_path = "."; // 默认当前目录
    }

    // 检查根目录是否存在
    if (!fs::exists(config.root_path)) {
        std::cerr << "Error: Path '" << config.root_path << "' does not exist\n";
        exit(EXIT_FAILURE);
    }

    // 检查根目录是否为目录
    if (!fs::is_directory(config.root_path)) {
        std::cerr << "Error: Path '" << config.root_path << "' is not a directory\n";
        exit(EXIT_FAILURE);
    }

    return config;
}

// 保存输出到文件
void save_output_to_file(const std::string& output, const std::string& file_path) {
    try {
        std::ofstream file(file_path);
        if (!file) {
            throw std::runtime_error("Failed to open file for writing");
        }

        file << output;
        file.close();

        std::cout << "Output saved to '" << file_path << "'\n";
    } catch (const std::exception& e) {
        std::cerr << "Error: Failed to save output to file '" << file_path << "': " << e.what() << std::endl;
        exit(EXIT_FAILURE);
    }
}

} // namespace tree_scope

int main(int argc, char* argv[]) {
    try {
        // 解析命令行参数
        tree_scope::Config config = tree_scope::parse_args(argc, argv);

        // 创建目录树
        tree_scope::DirectoryTree directory_tree(config.root_path);
        directory_tree.build(config);

        // 创建渲染器
        auto renderer = tree_scope::RendererFactory::create_renderer(config.render_type, config);

        // 渲染目录树
        renderer->render(directory_tree.get_root());

        // 获取渲染结果
        std::string output = renderer->get_result();

        // 输出结果
        if (config.output_file.empty()) {
            // 输出到控制台
            std::cout << output;
        } else {
            // 保存到文件
            tree_scope::save_output_to_file(output, config.output_file);
        }

        return EXIT_SUCCESS;
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return EXIT_FAILURE;
    } catch (...) {
        std::cerr << "Error: Unknown error occurred\n";
        return EXIT_FAILURE;
    }
}
