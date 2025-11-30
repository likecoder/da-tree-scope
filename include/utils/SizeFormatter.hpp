#ifndef SIZE_FORMATTER_HPP
#define SIZE_FORMATTER_HPP

#include <cstdint>
#include <string>
#include <vector>

namespace tree_scope {

// 文件大小格式化类
class SizeFormatter {
public:
    SizeFormatter() = default;
    ~SizeFormatter() = default;

    // 格式化文件大小为人类可读的格式
    static std::string format(uintmax_t size);
    
    // 格式化文件大小为指定单位的格式
    static std::string format(uintmax_t size, const std::string& unit);
    
    // 获取文件大小的最佳单位
    static std::string get_best_unit(uintmax_t size);
    
    // 转换文件大小到指定单位
    static double convert(uintmax_t size, const std::string& unit);

private:
    // 单位名称
    static const std::vector<std::string> UNITS;
    
    // 单位对应的字节数
    static const std::vector<uintmax_t> UNIT_BYTES;
};

} // namespace tree_scope

#endif // SIZE_FORMATTER_HPP