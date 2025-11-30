#include "../../include/utils/StringUtils.hpp"
#include <algorithm>
#include <cctype>
#include <sstream>

namespace tree_scope {

// 非模板版本的format_recursive实现
void StringUtils::format_recursive(std::stringstream& ss, const std::vector<std::string>& parts, size_t index) {
    while (index < parts.size()) {
        ss << parts[index];
        index++;
    }
}


std::vector<std::string> StringUtils::split(const std::string& str, char delimiter) {
    std::vector<std::string> parts;
    std::stringstream ss(str);
    std::string part;

    while (std::getline(ss, part, delimiter)) {
        parts.push_back(part);
    }

    // 如果字符串以分隔符结尾，添加一个空字符串
    if (!str.empty() && str.back() == delimiter) {
        parts.push_back("");
    }

    return parts;
}

std::string StringUtils::join(const std::vector<std::string>& parts, const std::string& delimiter) {
    if (parts.empty()) {
        return "";
    }

    std::stringstream ss;
    ss << parts[0];

    for (size_t i = 1; i < parts.size(); ++i) {
        ss << delimiter << parts[i];
    }

    return ss.str();
}

std::string StringUtils::ltrim(const std::string& str) {
    std::string result = str;
    result.erase(result.begin(), std::find_if(result.begin(), result.end(), [](unsigned char ch) {
        return !std::isspace(ch);
    }));
    return result;
}

std::string StringUtils::rtrim(const std::string& str) {
    std::string result = str;
    result.erase(std::find_if(result.rbegin(), result.rend(), [](unsigned char ch) {
        return !std::isspace(ch);
    }).base(), result.end());
    return result;
}

std::string StringUtils::trim(const std::string& str) {
    return rtrim(ltrim(str));
}

std::string StringUtils::to_lower(const std::string& str) {
    std::string result = str;
    std::transform(result.begin(), result.end(), result.begin(), [](unsigned char ch) {
        return std::tolower(ch);
    });
    return result;
}

std::string StringUtils::to_upper(const std::string& str) {
    std::string result = str;
    std::transform(result.begin(), result.end(), result.begin(), [](unsigned char ch) {
        return std::toupper(ch);
    });
    return result;
}

bool StringUtils::starts_with(const std::string& str, const std::string& prefix) {
    if (prefix.length() > str.length()) {
        return false;
    }
    return std::equal(prefix.begin(), prefix.end(), str.begin());
}

bool StringUtils::ends_with(const std::string& str, const std::string& suffix) {
    if (suffix.length() > str.length()) {
        return false;
    }
    return std::equal(suffix.rbegin(), suffix.rend(), str.rbegin());
}

std::string StringUtils::replace_all(const std::string& str, const std::string& from, const std::string& to) {
    if (from.empty()) {
        return str;
    }

    std::string result = str;
    size_t start_pos = 0;

    while ((start_pos = result.find(from, start_pos)) != std::string::npos) {
        result.replace(start_pos, from.length(), to);
        start_pos += to.length(); // 避免重叠替换
    }

    return result;
}

bool StringUtils::is_blank(const std::string& str) {
    return trim(str).empty();
}

std::string StringUtils::escape_html(const std::string& str) {
    std::string result = str;
    result = replace_all(result, "&", "&amp;");
    result = replace_all(result, "<", "&lt;");
    result = replace_all(result, ">", "&gt;");
    result = replace_all(result, "\"", "&quot;");
    result = replace_all(result, "'", "&#039;");
    return result;
}

std::string StringUtils::escape_json(const std::string& str) {
    std::string result = str;
    result = replace_all(result, "\\", "\\\\");
    result = replace_all(result, "\"", "\\\"");
    result = replace_all(result, "\b", "\\b");
    result = replace_all(result, "\f", "\\f");
    result = replace_all(result, "\n", "\\n");
    result = replace_all(result, "\r", "\\r");
    result = replace_all(result, "\t", "\\t");
    return result;
}

} // namespace tree_scope