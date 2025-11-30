#include "TreeScope.h"
#include <iostream>
#include <algorithm>
#include <iomanip>
#include <sstream>
#include <fstream>
#include <cctype>

using namespace std;
namespace fs = std::filesystem;

// DirectoryTraverser implementation
DirectoryTraverser::DirectoryTraverser(fs::path root_path)
    : root_path_(std::move(root_path)), max_depth_(std::numeric_limits<size_t>::max()),
      show_hidden_(false), sort_option_(SortOption::Name), sort_reverse_(false) {}

void DirectoryTraverser::set_max_depth(size_t depth) {
    max_depth_ = depth;
}

void DirectoryTraverser::add_blacklist_pattern(const string& pattern) {
    blacklist_.emplace_back(pattern, regex::ECMAScript | regex::icase);
}

void DirectoryTraverser::set_show_hidden(bool show) {
    show_hidden_ = show;
}

void DirectoryTraverser::set_sort_option(SortOption option, bool reverse) {
    sort_option_ = option;
    sort_reverse_ = reverse;
}

void DirectoryTraverser::set_render_strategy(unique_ptr<IRenderStrategy> strategy) {
    render_strategy_ = std::move(strategy);
}

bool DirectoryTraverser::is_blacklisted(const fs::path& path) const {
    const string filename = path.filename().string();
    for (const auto& pattern : blacklist_) {
        if (regex_match(filename, pattern)) {
            return true;
        }
    }
    return false;
}

bool DirectoryTraverser::is_hidden_file(const fs::path& path) const {
    const string filename = path.filename().string();
    return !filename.empty() && filename[0] == '.';
}

FileType DirectoryTraverser::determine_file_type(const fs::path& path) const {
    if (fs::is_directory(path)) {
        return FileType::Directory;
    }
    if (fs::is_symlink(path)) {
        return FileType::SymbolicLink;
    }
    if (fs::is_regular_file(path)) {
        // Check if executable (simplified)
        string ext;
        #ifdef _WIN32
            ext = path.extension().string();
            if (ext == ".exe" || ext == ".com" || ext == ".bat" || ext == ".cmd") {
                return FileType::Executable;
            }
        #else
            // Check execute permissions
            if ((fs::status(path).permissions() & (fs::perms::owner_exec | fs::perms::group_exec | fs::perms::others_exec)) != fs::perms::none) {
                return FileType::Executable;
            }
            ext = path.extension().string();
        #endif
        // Check if archive
        const vector<string> archive_exts = {".zip", ".rar", ".7z", ".tar", ".gz", ".bz2", ".xz"};
        if (find(archive_exts.begin(), archive_exts.end(), ext) != archive_exts.end()) {
            return FileType::Archive;
        }
    }
    return FileType::Other;
}

uintmax_t DirectoryTraverser::calculate_directory_size(const fs::path& dir_path) const {
    uintmax_t size = 0;
    try {
        for (const auto& entry : fs::recursive_directory_iterator(dir_path)) {
            if (fs::is_regular_file(entry)) {
                size += fs::file_size(entry);
            }
        }
    } catch (const fs::filesystem_error&) {
        // Ignore permission errors
    }
    return size;
}

size_t DirectoryTraverser::count_directory_items(const fs::path& dir_path) const {
    size_t count = 0;
    try {
        for (const auto& entry : fs::directory_iterator(dir_path)) {
            ++count;
        }
    } catch (const fs::filesystem_error&) {
        // Ignore permission errors
    }
    return count;
}

FileMetadata DirectoryTraverser::get_metadata(const fs::path& path) const {
    FileMetadata metadata;
    metadata.path = path;
    metadata.type = determine_file_type(path);
    metadata.is_hidden = is_hidden_file(path);
    
    try {
        if (metadata.type == FileType::Directory) {
            metadata.size = calculate_directory_size(path);
            metadata.item_count = count_directory_items(path);
        } else if (fs::is_regular_file(path)) {
            metadata.size = fs::file_size(path);
            metadata.item_count = 0;
        } else {
            metadata.size = 0;
            metadata.item_count = 0;
        }
        // 暂时不处理时间戳，避免类型转换错误
        metadata.last_modified = std::chrono::system_clock::time_point();
    } catch (const fs::filesystem_error&) {
        metadata.size = 0;
        metadata.item_count = 0;
        metadata.last_modified = std::chrono::system_clock::time_point();
    }
    
    return metadata;
}

void DirectoryTraverser::sort_files(vector<FileMetadata>& files) const {
    auto compare = [this](const FileMetadata& a, const FileMetadata& b) {
        // Directories first
        if (a.type == FileType::Directory && b.type != FileType::Directory) {
            return true;
        }
        if (a.type != FileType::Directory && b.type == FileType::Directory) {
            return false;
        }
        
        // Then sort by selected option
        switch (sort_option_) {
            case SortOption::Name:
                return a.path.filename().string() < b.path.filename().string();
            case SortOption::Size:
                return a.size < b.size;
            case SortOption::LastModified:
                return a.last_modified < b.last_modified;
            default:
                return false;
        }
    };
    
    sort(files.begin(), files.end(), compare);
    
    if (sort_reverse_) {
        reverse(files.begin(), files.end());
    }
}

void DirectoryTraverser::traverse_recursive(const fs::path& current_path, size_t current_depth,
                                           vector<FileMetadata>& result) const {
    if (current_depth > max_depth_) {
        return;
    }
    
    try {
        vector<FileMetadata> current_files;
        
        for (const auto& entry : fs::directory_iterator(current_path)) {
            const fs::path entry_path = entry.path();
            
            if (is_blacklisted(entry_path)) {
                continue;
            }
            if (!show_hidden_ && is_hidden_file(entry_path)) {
                continue;
            }
            
            FileMetadata metadata = get_metadata(entry_path);
            current_files.push_back(metadata);
        }
        
        sort_files(current_files);
        
        for (const auto& metadata : current_files) {
            result.push_back(metadata);
            
            if (metadata.type == FileType::Directory) {
                traverse_recursive(metadata.path, current_depth + 1, result);
            }
        }
    } catch (const fs::filesystem_error&) {
        // Ignore permission errors
    }
}

void DirectoryTraverser::execute() {
    if (!render_strategy_) {
        cerr << "Error: No render strategy set!" << endl;
        return;
    }
    
    if (!fs::exists(root_path_) || !fs::is_directory(root_path_)) {
        cerr << "Error: Invalid root directory path!" << endl;
        return;
    }
    
    vector<FileMetadata> files;
    traverse_recursive(root_path_, 0, files);
    
    render_strategy_->render(root_path_, files);
}

// ConsoleRenderStrategy implementation
string ConsoleRenderStrategy::get_file_color(const FileMetadata& metadata) const {
    switch (metadata.type) {
        case FileType::Directory:
            return "\033[1;34m"; // Bold blue
        case FileType::Executable:
            return "\033[1;32m"; // Bold green
        case FileType::Archive:
            return "\033[1;31m"; // Bold red
        case FileType::SymbolicLink:
            return "\033[1;36m"; // Bold cyan
        default:
            return "\033[0m"; // Default
    }
}

string ConsoleRenderStrategy::get_human_readable_size(uintmax_t size) const {
    const vector<string> units = {"B", "KB", "MB", "GB", "TB"};
    double dsize = static_cast<double>(size);
    int unit_index = 0;
    
    while (dsize >= 1024 && unit_index < units.size() - 1) {
        dsize /= 1024;
        ++unit_index;
    }
    
    ostringstream oss;
    oss << fixed << setprecision(1) << dsize << " " << units[unit_index];
    return oss.str();
}

void ConsoleRenderStrategy::render_tree(const fs::path& root_path, const std::vector<FileMetadata>& files,
                                       const string& prefix, bool is_last, size_t& current_index) const {
    
    if (current_index >= files.size()) {
        return;
    }
    
    const FileMetadata& metadata = files[current_index++];
    
    // Calculate depth
    string path_str = metadata.path.relative_path().string();
    size_t depth = std::count(path_str.begin(), path_str.end(), '/') + (metadata.path == root_path ? 0 : 1);
    
    // Print tree lines
    cout << prefix;
    if (is_last) {
        cout << "└── ";
    } else {
        cout << "├── ";
    }
    
    // Print filename with color
    const string color = get_file_color(metadata);
    cout << color << metadata.path.filename().string() << "\033[0m";
    
    // Print metadata
    if (metadata.type == FileType::Directory) {
        cout << " (" << metadata.item_count << " items, " << get_human_readable_size(metadata.size) << ")";
    } else {
        cout << " (" << get_human_readable_size(metadata.size) << ")";
    }
    
    cout << endl;
    
    // Check if there are more files at this depth
    bool has_more = false;
    if (current_index < files.size()) {
        const FileMetadata& next_metadata = files[current_index];
        string next_path_str = next_metadata.path.relative_path().string();
        size_t next_depth = std::count(next_path_str.begin(), next_path_str.end(), '/') + (next_metadata.path == root_path ? 0 : 1);
        has_more = (next_depth == depth);
    }
    
    // Prepare prefix for children
    string child_prefix = prefix;
    if (is_last) {
        child_prefix += "    ";
    } else {
        child_prefix += "│   ";
    }
    
    // If this is a directory, render its children
    if (metadata.type == FileType::Directory) {
        if (current_index < files.size()) {
            const FileMetadata& next_metadata = files[current_index];
            string next_path_str = next_metadata.path.relative_path().string();
            size_t next_depth = std::count(next_path_str.begin(), next_path_str.end(), '/') + (next_metadata.path == root_path ? 0 : 1);
            if (next_depth > depth) {
                render_tree(root_path, files, child_prefix, !has_more, current_index);
            }
        }
    }
    
    // Render next sibling
    if (has_more) {
        render_tree(root_path, files, prefix, false, current_index);
    }
}

void ConsoleRenderStrategy::render(const fs::path& root_path, const vector<FileMetadata>& files) {
    cout << root_path.string() << " (" << files.size() << " items)" << endl;
    
    if (files.empty()) {
        return;
    }
    
    size_t current_index = 0;
    render_tree(root_path, files, "", true, current_index);
}

// MarkdownRenderStrategy implementation
string MarkdownRenderStrategy::get_file_icon(const FileMetadata& metadata) const {
    switch (metadata.type) {
        case FileType::Directory:
            return "📁 ";
        case FileType::Executable:
            return "⚡ ";
        case FileType::Archive:
            return "🗜️ ";
        case FileType::SymbolicLink:
            return "🔗 ";
        default:
            return "📄 ";
    }
}

void MarkdownRenderStrategy::render_markdown_tree(const fs::path& root_path, const vector<FileMetadata>& files,
                                                 int level, size_t& current_index) const {
    
    if (current_index >= files.size()) {
        return;
    }
    
    const FileMetadata& metadata = files[current_index++];
    
    // Calculate depth
    string path_str = metadata.path.relative_path().string();
    size_t depth = std::count(path_str.begin(), path_str.end(), '/') + (metadata.path == root_path ? 0 : 1);
    
    // Print markdown list
    cout << string(depth * 2, ' ') << "- " << get_file_icon(metadata) << metadata.path.filename().string();
    
    // Print metadata
    if (metadata.type == FileType::Directory) {
        cout << " (" << metadata.item_count << " items, " << metadata.size << " bytes)";
    } else {
        cout << " (" << metadata.size << " bytes)";
    }
    
    cout << endl;
    
    // If this is a directory, render its children
    if (metadata.type == FileType::Directory) {
        if (current_index < files.size()) {
            const FileMetadata& next_metadata = files[current_index];
            string next_path_str = next_metadata.path.relative_path().string();
        size_t next_depth = std::count(next_path_str.begin(), next_path_str.end(), '/') + (next_metadata.path == root_path ? 0 : 1);
            if (next_depth > depth) {
                render_markdown_tree(root_path, files, level + 1, current_index);
            }
        }
    }
    
    // Render next sibling
    if (current_index < files.size()) {
        const FileMetadata& next_metadata = files[current_index];
        string next_path_str = next_metadata.path.relative_path().string();
        size_t next_depth = std::count(next_path_str.begin(), next_path_str.end(), '/') + (next_metadata.path == root_path ? 0 : 1);
        if (next_depth == depth) {
            render_markdown_tree(root_path, files, level, current_index);
        }
    }
}

void MarkdownRenderStrategy::render(const fs::path& root_path, const vector<FileMetadata>& files) {
    cout << "# Directory Tree: " << root_path.string() << endl;
    cout << endl;
    cout << "Total items: " << files.size() << endl;
    cout << endl;
    
    if (files.empty()) {
        return;
    }
    
    size_t current_index = 0;
    render_markdown_tree(root_path, files, 0, current_index);
}

// JsonRenderStrategy implementation
string JsonRenderStrategy::escape_json_string(const string& s) const {
    ostringstream oss;
    for (char c : s) {
        switch (c) {
            case '"': oss << '\\' << '"'; break;
            case '\\': oss << '\\' << '\\'; break;
            case '\b': oss << '\\' << 'b'; break;
            case '\f': oss << '\\' << 'f'; break;
            case '\n': oss << '\\' << 'n'; break;
            case '\r': oss << '\\' << 'r'; break;
            case '\t': oss << '\\' << 't'; break;
            default:
                if (static_cast<unsigned char>(c) < 0x20 || static_cast<unsigned char>(c) > 0x7E) {
                    oss << "\\u" << hex << setw(4) << setfill('0') << static_cast<int>(static_cast<unsigned char>(c));
                } else {
                    oss << c;
                }
        }
    }
    return oss.str();
}

void JsonRenderStrategy::render_json_node(const FileMetadata& metadata, const vector<FileMetadata>& children,
                                         ostream& os, int indent) const {
    const string indent_str(indent * 2, ' ');
    
    os << indent_str << "{" << endl;
    os << indent_str << "  \"name\": \"" << escape_json_string(metadata.path.filename().string()) << "\"," << endl;
    os << indent_str << "  \"path\": \"" << escape_json_string(metadata.path.string()) << "\"," << endl;
    os << indent_str << "  \"type\": " << static_cast<int>(metadata.type) << "," << endl;
    os << indent_str << "  \"size\": " << metadata.size << "," << endl;
    os << indent_str << "  \"is_hidden\": " << (metadata.is_hidden ? "true" : "false") << "," << endl;
    os << indent_str << "  \"item_count\": " << metadata.item_count << "," << endl;
    
    if (metadata.type == FileType::Directory) {
        os << indent_str << "  \"children\": [" << endl;
        
        for (size_t i = 0; i < children.size(); ++i) {
            const FileMetadata& child = children[i];
            vector<FileMetadata> grand_children;
            
            // Find grand children
            for (const FileMetadata& gc : children) {
                if (gc.path.parent_path() == child.path && gc.path != child.path) {
                    grand_children.push_back(gc);
                }
            }
            
            render_json_node(child, grand_children, os, indent + 2);
            
            if (i < children.size() - 1) {
                os << "," << endl;
            } else {
                os << endl;
            }
        }
        
        os << indent_str << "  ]" << endl;
    } else {
        os << indent_str << "  \"children\": []" << endl;
    }
    
    os << indent_str << "}";
}

void JsonRenderStrategy::render(const fs::path& root_path, const vector<FileMetadata>& files) {
    // Find root children
    vector<FileMetadata> root_children;
    for (const FileMetadata& metadata : files) {
        if (metadata.path.parent_path() == root_path) {
            root_children.push_back(metadata);
        }
    }
    
    // Create root metadata
    FileMetadata root_metadata;
    root_metadata.path = root_path;
    root_metadata.type = fs::is_directory(root_path) ? FileType::Directory : FileType::Other;
    root_metadata.size = 0; // Will be calculated
    // 检查文件是否隐藏
    const string filename = root_path.filename().string();
    root_metadata.is_hidden = !filename.empty() && filename[0] == '.';
    root_metadata.item_count = root_children.size();
    root_metadata.last_modified = std::chrono::system_clock::time_point();
    
    // Calculate root size
    for (const FileMetadata& metadata : files) {
        root_metadata.size += metadata.size;
    }
    
    // Render JSON
    cout << "{" << endl;
    cout << "  \"root\": ";
    render_json_node(root_metadata, root_children, cout, 2);
    cout << endl;
    cout << "}" << endl;
}