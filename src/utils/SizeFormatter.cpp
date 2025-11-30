#include "../../include/utils/SizeFormatter.hpp"
#include <vector>
#include <algorithm>
#include <cmath>
#include <sstream>
#include <iomanip>

namespace tree_scope {

// 单位名称
const std::vector<std::string> SizeFormatter::UNITS = {
    "B",  "KB", "MB", "GB", "TB", "PB", "EB", "ZB", "YB"
};

// 单位对应的字节数
const std::vector<uintmax_t> SizeFormatter::UNIT_BYTES = {
    1ULL,                    // B
    1ULL << 10,             // KB (1024 B)
    1ULL << 20,             // MB (1024 KB)
    1ULL << 30,             // GB (1024 MB)
    1ULL << 40,             // TB (1024 GB)
    1ULL << 50,             // PB (1024 TB)
    1ULL << 60,             // EB (1024 PB)
    1ULL << 70,             // ZB (1024 EB)
    1ULL << 80              // YB (1024 ZB)
};

std::string SizeFormatter::format(uintmax_t size) {
    if (size == 0) {
        return "0 B";
    }

    std::string unit = get_best_unit(size);
    double converted_size = convert(size, unit);

    std::stringstream ss;
    ss << std::fixed << std::setprecision(2) << converted_size << " " << unit;

    return ss.str();
}

std::string SizeFormatter::format(uintmax_t size, const std::string& unit) {
    if (size == 0) {
        return "0 " + unit;
    }

    double converted_size = convert(size, unit);

    std::stringstream ss;
    ss << std::fixed << std::setprecision(2) << converted_size << " " << unit;

    return ss.str();
}

std::string SizeFormatter::get_best_unit(uintmax_t size) {
    if (size == 0) {
        return "B";
    }

    int unit_index = static_cast<int>(std::log2(size) / 10);
    unit_index = std::min(unit_index, static_cast<int>(UNITS.size() - 1));

    return UNITS[unit_index];
}

double SizeFormatter::convert(uintmax_t size, const std::string& unit) {
    auto it = std::find(UNITS.begin(), UNITS.end(), unit);
    if (it == UNITS.end()) {
        // 如果单位无效，默认转换为B
        return static_cast<double>(size);
    }

    int unit_index = static_cast<int>(it - UNITS.begin());
    uintmax_t unit_bytes = UNIT_BYTES[unit_index];

    return static_cast<double>(size) / static_cast<double>(unit_bytes);
}

} // namespace tree_scope