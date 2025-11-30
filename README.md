# tree-scope

A cross-platform disk directory tree generator written in C++17.

## Features

- **Recursive Traversal Engine**: Uses the standard filesystem library to perform depth-first traversal of all nodes from a specified root directory.
- **Depth Limitation**: Allows users to set a maximum recursion level to prevent excessive output.
- **Content Filtering**: Provides a blacklist mechanism to ignore files or folders matching specific name patterns (e.g., version control directories, temporary files).
- **Flexible Sorting**: Supports sorting items in the same directory by name, file size, or modification time.
- **Hidden File Control**: Provides an option to control whether to display hidden files starting with a dot.
- **Metadata Enhancement**: Displays human-readable file sizes with unit conversion and recursively calculates the total size and item count for directory nodes.
- **Syntax Highlighting**: Uses ANSI escape codes to colorize different file types (directories, executables, archives, text files) for easy visual distinction.
- **Multi-Format Export**: Supports outputting the directory tree in three formats:
  - Console: Beautiful colored tree structure
  - Markdown: Markdown code block format for documentation
  - JSON: Structured data format for third-party tools

## Installation

### Prerequisites

- C++17 compatible compiler (GCC 8+, Clang 7+, MSVC 2019+)
- CMake 3.10 or higher

### Building from Source

1. Clone the repository:
```bash
git clone https://github.com/yourusername/tree-scope.git
cd tree-scope
```

2. Create a build directory:
```bash
mkdir build
cd build
```

3. Configure the project with CMake:
```bash
cmake ..
```

4. Build the project:
```bash
cmake --build .
```

5. Install the executable:
```bash
cmake --install .
```

## Usage

### Command Line Options

```
Usage: tree-scope [OPTIONS] [ROOT_PATH]
Generate a directory tree with various output formats.

Options:
  -d, --depth N          Set maximum recursion depth (default: unlimited)
  -s, --sort TYPE        Sort items by name, size, or modified time (default: name)
  -f, --format TYPE      Output format: console, markdown, json (default: console)
  -o, --output FILE      Write output to file instead of console
  -H, --show-hidden      Show hidden files and directories
  -b, --blacklist ITEM  Add item to blacklist (can be used multiple times)
  -h, --help             Show this help message and exit
  -v, --version          Show version information and exit

Sort types:
  name                    Sort by item name
  size                    Sort by item size (largest first)
  modified                Sort by last modified time (newest first)

Output formats:
  console                 Colored console output with tree structure
  markdown                Markdown list with icons and file information
  json                    JSON object with detailed file information
```

### Examples

1. Generate a directory tree for the current directory:
```bash
tree-scope
```

2. Generate a directory tree for the Documents folder with a maximum depth of 2:
```bash
tree-scope -d 2 ~/Documents
```

3. Generate a directory tree sorted by file size:
```bash
tree-scope -s size ~/Downloads
```

4. Generate a Markdown file of the Projects folder:
```bash
tree-scope -f markdown -o tree.md ~/Projects
```

5. Generate a JSON file of the Code folder, excluding node_modules and __pycache__:
```bash
tree-scope -f json -o tree.json -b node_modules -b __pycache__ ~/Code
```

## Project Structure

```
tree-scope/
├── include/
│   ├── renderers/
│   │   ├── Renderer.hpp
│   │   ├── ConsoleRenderer.hpp
│   │   ├── MarkdownRenderer.hpp
│   │   └── JsonRenderer.hpp
│   ├── utils/
│   │   ├── FileUtils.hpp
│   │   ├── StringUtils.hpp
│   │   └── SizeFormatter.hpp
│   ├── DirectoryTree.hpp
│   ├── FileSystemWalker.hpp
│   └── Config.hpp
├── src/
│   ├── renderers/
│   │   ├── Renderer.cpp
│   │   ├── ConsoleRenderer.cpp
│   │   ├── MarkdownRenderer.cpp
│   │   └── JsonRenderer.cpp
│   ├── utils/
│   │   ├── FileUtils.cpp
│   │   ├── StringUtils.cpp
│   │   └── SizeFormatter.cpp
│   ├── DirectoryTree.cpp
│   ├── FileSystemWalker.cpp
│   └── main.cpp
├── CMakeLists.txt
└── README.md
```

## License

This project is licensed under the MIT License.

## Contributing

Contributions are welcome! Please feel free to submit a Pull Request.
