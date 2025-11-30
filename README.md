# TreeScope - Cross-Platform Directory Tree Generator

TreeScope is a powerful and flexible directory tree generator written in C++17. It provides a beautiful console output with syntax highlighting, as well as support for exporting to Markdown and JSON formats.

## Features

### 🌳 Core Features
- **Recursive Directory Traversal**: Depth-first traversal of file systems
- **Cross-Platform**: Works on Windows, macOS, and Linux
- **Strategy Pattern**: Separation of traversal logic and rendering

### 🎨 Console Output
- **Unicode Tree Lines**: Beautiful and aligned tree structure using Unicode characters
- **ANSI Syntax Highlighting**: Color-coded files based on type (directories, executables, archives, etc.)
- **Human-Readable Sizes**: Automatic unit conversion (B, KB, MB, GB, TB)

### ⚙️ Customization
- **Depth Limit**: Set maximum recursion depth to prevent excessive output
- **Blacklist Filter**: Ignore files/directories matching specific patterns (e.g., `.git`, `node_modules`)
- **Sort Options**: Sort by name, size, or last modified time
- **Hidden Files**: Option to show/hide dotfiles and hidden directories

### 📊 Metadata Display
- **File Sizes**: Display size for both files and directories (recursive calculation for directories)
- **Item Counts**: Show number of items inside each directory
- **Last Modified Time**: Available in JSON output

### 📤 Export Formats
- **Console**: Interactive, color-coded output
- **Markdown**: For documentation and README files
- **JSON**: For machine processing and third-party tools

## Installation

### Prerequisites
- C++17 compatible compiler (GCC 8+, Clang 7+, MSVC 2019+)
- CMake 3.14+

### Building

```bash
# Create build directory
mkdir build && cd build

# Configure CMake
cmake ..

# Build the project
cmake --build .

# Install (optional)
cmake --install .
```

## Usage

### Basic Usage

```bash
# Display current directory
./tree-scope

# Display specific directory
./tree-scope /path/to/directory
```

### Advanced Options

```bash
# Limit depth to 2 levels
./tree-scope -d 2 .

# Show hidden files
./tree-scope -H .

# Sort by file size in reverse order
./tree-scope -s size -r .

# Blacklist specific patterns
./tree-scope -b ".git" -b "node_modules" -b ".DS_Store" .

# Export to Markdown
./tree-scope -f markdown . > directory_tree.md

# Export to JSON
./tree-scope -f json . > directory_tree.json
```

### Command Line Options

| Option | Long Form | Description |
|--------|-----------|-------------|
| `-h` | `--help` | Show help message |
| `-d N` | `--depth N` | Maximum recursion depth |
| `-b PATTERN` | `--blacklist PATTERN` | Add blacklist pattern (can be used multiple times) |
| `-s OPTION` | `--sort OPTION` | Sort by: `name` (default), `size`, `time` |
| `-r` | `--reverse` | Reverse sort order |
| `-H` | `--show-hidden` | Show hidden files and directories |
| `-f FORMAT` | `--format FORMAT` | Output format: `console` (default), `markdown`, `json` |

## Examples

### Console Output

```
./tree-scope
├── src/
│   ├── main.cpp
│   └── TreeScope.cpp
├── include/
│   └── TreeScope.h
├── CMakeLists.txt
└── README.md
```

### Markdown Output

```markdown
# Directory Tree: .

Total items: 5

  - 📁 src (2 items, 10240 bytes)
    - 📄 main.cpp (5120 bytes)
    - 📄 TreeScope.cpp (5120 bytes)
  - 📁 include (1 item, 2048 bytes)
    - 📄 TreeScope.h (2048 bytes)
  - 📄 CMakeLists.txt (1024 bytes)
  - 📄 README.md (2048 bytes)
```

### JSON Output

```json
{
  "root": {
    "name": ".",
    "path": "/current/directory",
    "type": 0,
    "size": 15360,
    "is_hidden": false,
    "item_count": 4,
    "children": [
      {
        "name": "src",
        "path": "/current/directory/src",
        "type": 0,
        "size": 10240,
        "is_hidden": false,
        "item_count": 2,
        "children": [
          {
            "name": "main.cpp",
            "path": "/current/directory/src/main.cpp",
            "type": 4,
            "size": 5120,
            "is_hidden": false,
            "item_count": 0,
            "children": []
          },
          {
            "name": "TreeScope.cpp",
            "path": "/current/directory/src/TreeScope.cpp",
            "type": 4,
            "size": 5120,
            "is_hidden": false,
            "item_count": 0,
            "children": []
          }
        ]
      }
    ]
  }
}
```

## License

MIT License

## Contributing

Contributions are welcome! Please feel free to submit a Pull Request.
