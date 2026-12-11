#include <string>
#include <algorithm>
#include <ranges>

inline void constexpr strip(std::string& str) {
    str.erase(std::remove_if(str.begin(), str.end(), isspace), str.end());
}

inline constexpr auto isspace_filter() {
    return std::ranges::views::filter([](auto it){ return !isspace(it); });
}