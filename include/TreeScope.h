#ifndef TREE_SCOPE_H
#define TREE_SCOPE_H

#include <filesystem>
#include <string>
#include <vector>
#include <memory>
#include <functional>
#include <chrono>
#include <regex>

namespace fs = std::filesystem;

// File type enum
enum class FileType {
    Directory,
    File,
    Executable,
    Archive,
    SymbolicLink,
    Other
};

// File metadata struct
struct FileMetadata {
    fs::path path;
    FileType type;
    uintmax_t size;
    std::chrono::system_clock::time_point last_modified;
    bool is_hidden;
    size_t item_count; // For directories: number of items inside
};

// Sort options
enum class SortOption {
    Name,
    Size,
    LastModified
};

// Render strategy interface (Strategy Pattern)
class IRenderStrategy {
public:
    virtual ~IRenderStrategy() = default;
    virtual void render(const fs::path& root_path, const std::vector<FileMetadata>& files) = 0;
};

// Directory traverser class
class DirectoryTraverser {
private:
    fs::path root_path_;
    size_t max_depth_;
    std::vector<std::regex> blacklist_;
    bool show_hidden_;
    SortOption sort_option_;
    bool sort_reverse_;
    std::unique_ptr<IRenderStrategy> render_strategy_;

    // Helper methods
    bool is_blacklisted(const fs::path& path) const;
    bool is_hidden_file(const fs::path& path) const;
    FileType determine_file_type(const fs::path& path) const;
    uintmax_t calculate_directory_size(const fs::path& dir_path) const;
    size_t count_directory_items(const fs::path& dir_path) const;
    FileMetadata get_metadata(const fs::path& path) const;
    void sort_files(std::vector<FileMetadata>& files) const;
    void traverse_recursive(const fs::path& current_path, size_t current_depth,
                          std::vector<FileMetadata>& result) const;

public:
    DirectoryTraverser(fs::path root_path);
    
    // Configuration methods
    void set_max_depth(size_t depth);
    void add_blacklist_pattern(const std::string& pattern);
    void set_show_hidden(bool show);
    void set_sort_option(SortOption option, bool reverse = false);
    void set_render_strategy(std::unique_ptr<IRenderStrategy> strategy);
    
    // Execute traversal and render
    void execute();
};

// Console render strategy
class ConsoleRenderStrategy : public IRenderStrategy {
private:
    void render_tree(const fs::path& root_path, const std::vector<FileMetadata>& files,
                    const std::string& prefix, bool is_last, size_t& current_index) const;
    std::string get_file_color(const FileMetadata& metadata) const;
    std::string get_human_readable_size(uintmax_t size) const;

public:
    void render(const fs::path& root_path, const std::vector<FileMetadata>& files) override;
};

// Markdown render strategy
class MarkdownRenderStrategy : public IRenderStrategy {
private:
    void render_markdown_tree(const fs::path& root_path, const std::vector<FileMetadata>& files,
                             int level, size_t& current_index) const;
    std::string get_file_icon(const FileMetadata& metadata) const;

public:
    void render(const fs::path& root_path, const std::vector<FileMetadata>& files) override;
};

// JSON render strategy
class JsonRenderStrategy : public IRenderStrategy {
private:
    void render_json_node(const FileMetadata& metadata, const std::vector<FileMetadata>& children,
                         std::ostream& os, int indent = 0) const;
    std::string escape_json_string(const std::string& s) const;

public:
    void render(const fs::path& root_path, const std::vector<FileMetadata>& files) override;
};

#endif // TREE_SCOPE_H
