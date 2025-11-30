#include "TreeScope.h"
#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <cstdlib>

using namespace std;
namespace fs = std::filesystem;

void print_help() {
    cout << "TreeScope - A cross-platform directory tree generator" << endl;
    cout << "Usage: tree-scope [OPTIONS] [ROOT_PATH]" << endl;
    cout << endl;
    cout << "Options:" << endl;
    cout << "  -h, --help              Show this help message" << endl;
    cout << "  -d, --depth N           Maximum depth of recursion (default: unlimited)" << endl;
    cout << "  -b, --blacklist PATTERN Add blacklist pattern (can be used multiple times)" << endl;
    cout << "  -s, --sort OPTION       Sort by: name (default), size, time" << endl;
    cout << "  -r, --reverse           Reverse sort order" << endl;
    cout << "  -H, --show-hidden       Show hidden files and directories" << endl;
    cout << "  -f, --format FORMAT     Output format: console (default), markdown, json" << endl;
    cout << endl;
    cout << "Examples:" << endl;
    cout << "  tree-scope ." << endl;
    cout << "  tree-scope -d 2 -H /home/user" << endl;
    cout << "  tree-scope -b \".git\" -b \".DS_Store\" -f markdown ." << endl;
    cout << "  tree-scope -s size -r -f json /var/log" << endl;
}

int main(int argc, char* argv[]) {
    if (argc == 1) {
        print_help();
        return 0;
    }
    
    // Default values
    fs::path root_path = ".";
    size_t max_depth = numeric_limits<size_t>::max();
    vector<string> blacklist_patterns;
    SortOption sort_option = SortOption::Name;
    bool sort_reverse = false;
    bool show_hidden = false;
    string format = "console";
    
    // Parse command line arguments
    for (int i = 1; i < argc; ++i) {
        string arg = argv[i];
        
        if (arg == "-h" || arg == "--help") {
            print_help();
            return 0;
        } else if (arg == "-d" || arg == "--depth") {
            if (i + 1 < argc) {
                max_depth = static_cast<size_t>(stoul(argv[++i]));
            } else {
                cerr << "Error: -d/--depth requires a numeric argument" << endl;
                return 1;
            }
        } else if (arg == "-b" || arg == "--blacklist") {
            if (i + 1 < argc) {
                blacklist_patterns.push_back(argv[++i]);
            } else {
                cerr << "Error: -b/--blacklist requires a pattern argument" << endl;
                return 1;
            }
        } else if (arg == "-s" || arg == "--sort") {
            if (i + 1 < argc) {
                string sort_arg = argv[++i];
                if (sort_arg == "name") {
                    sort_option = SortOption::Name;
                } else if (sort_arg == "size") {
                    sort_option = SortOption::Size;
                } else if (sort_arg == "time") {
                    sort_option = SortOption::LastModified;
                } else {
                    cerr << "Error: Invalid sort option. Use name, size, or time." << endl;
                    return 1;
                }
            } else {
                cerr << "Error: -s/--sort requires an option argument" << endl;
                return 1;
            }
        } else if (arg == "-r" || arg == "--reverse") {
            sort_reverse = true;
        } else if (arg == "-H" || arg == "--show-hidden") {
            show_hidden = true;
        } else if (arg == "-f" || arg == "--format") {
            if (i + 1 < argc) {
                format = argv[++i];
                transform(format.begin(), format.end(), format.begin(), ::tolower);
                if (format != "console" && format != "markdown" && format != "json") {
                    cerr << "Error: Invalid format. Use console, markdown, or json." << endl;
                    return 1;
                }
            } else {
                cerr << "Error: -f/--format requires a format argument" << endl;
                return 1;
            }
        } else {
            // Assume it's the root path
            if (root_path == ".") {
                root_path = arg;
            } else {
                cerr << "Error: Too many arguments. Only one root path allowed." << endl;
                return 1;
            }
        }
    }
    
    // Create directory traverser
    DirectoryTraverser traverser(root_path);
    
    // Configure traverser
    traverser.set_max_depth(max_depth);
    for (const string& pattern : blacklist_patterns) {
        traverser.add_blacklist_pattern(pattern);
    }
    traverser.set_show_hidden(show_hidden);
    traverser.set_sort_option(sort_option, sort_reverse);
    
    // Set render strategy
    if (format == "markdown") {
        traverser.set_render_strategy(make_unique<MarkdownRenderStrategy>());
    } else if (format == "json") {
        traverser.set_render_strategy(make_unique<JsonRenderStrategy>());
    } else {
        traverser.set_render_strategy(make_unique<ConsoleRenderStrategy>());
    }
    
    // Execute traversal and render
    try {
        traverser.execute();
    } catch (const exception& e) {
        cerr << "Error: " << e.what() << endl;
        return 1;
    }
    
    return 0;
}
