#ifndef STRING_UTILS_HPP
#define STRING_UTILS_HPP

#include <string>
#include <vector>
#include <sstream>
#include <algorithm>
#include <cctype>

namespace tree_scope {

// 字符串工具类
class StringUtils {
public:
    StringUtils() = default;
    ~StringUtils() = default;

    // 分割字符串
    static std::vector<std::string> split(const std::string& str, char delimiter);
    
    // 连接字符串
    static std::string join(const std::vector<std::string>& parts, const std::string& delimiter);
    
    // 修剪字符串开头的空白字符
    static std::string ltrim(const std::string& str);
    
    // 修剪字符串结尾的空白字符
    static std::string rtrim(const std::string& str);
    
    // 修剪字符串开头和结尾的空白字符
    static std::string trim(const std::string& str);
    
    // 将字符串转换为小写
    static std::string to_lower(const std::string& str);
    
    // 将字符串转换为大写
    static std::string to_upper(const std::string& str);
    
    // 检查字符串是否以指定前缀开头
    static bool starts_with(const std::string& str, const std::string& prefix);
    
    // 检查字符串是否以指定后缀结尾
    static bool ends_with(const std::string& str, const std::string& suffix);
    
    // 替换字符串中的所有匹配项
    static std::string replace_all(const std::string& str, const std::string& from, const std::string& to);
    
    // 检查字符串是否为空或仅包含空白字符
    static bool is_blank(const std::string& str);
    
    // 格式化字符串
    template<typename... Args>
    static std::string format(const std::string& format, Args... args);
    
    // 转义HTML特殊字符
    static std::string escape_html(const std::string& str);
    
    // 转义JSON特殊字符
    static std::string escape_json(const std::string& str);

private:
    // 辅助函数：将参数转换为字符串
    template<typename T>
    static std::string to_string(const T& value);
    
    // 辅助函数：递归格式化字符串
    template<typename T, typename... Args>
    static void format_recursive(std::stringstream& ss, const std::vector<std::string>& parts, size_t index, const T& value, Args... args);
    
    // 辅助函数：结束递归格式化
    static void format_recursive(std::stringstream& ss, const std::vector<std::string>& parts, size_t index);
};

// 模板函数实现
template<typename T>
std::string StringUtils::to_string(const T& value) {
    std::stringstream ss;
    ss << value;
    return ss.str();
}

template<typename T, typename... Args>
void StringUtils::format_recursive(std::stringstream& ss, const std::vector<std::string>& parts, size_t index, const T& value, Args... args) {
    if (index < parts.size()) {
        ss << parts[index];
    }
    if (index < parts.size() - 1) {
        ss << value;
    }
    format_recursive(ss, parts, index + 1, args...);
}

// 非模板版本的format_recursive将在StringUtils.cpp中实现
static void format_recursive(std::stringstream& ss, const std::vector<std::string>& parts, size_t index);

template<typename... Args>
std::string StringUtils::format(const std::string& format_str, Args... args) {
    std::vector<std::string> parts = split(format_str, '{}');
    std::stringstream ss;
    format_recursive(ss, parts, 0, args...);
    return ss.str();
}

} // namespace tree_scope

#endif // STRING_UTILS_HPP