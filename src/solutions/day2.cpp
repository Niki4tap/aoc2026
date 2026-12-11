#include "day2.hpp"

#include <print>
#include <algorithm>
#include <format>
#include <stdexcept>
#include "../utils.hpp"

constexpr auto insn_to_idx_map = std::to_array<std::pair<char, size_t>>({
	std::pair{'r', 0},
	{'o', 1},
	{'y', 2},
	{'g', 3},
	{'b', 4},
	{'v', 5}
});

static size_t insn_to_idx(const char insn) {
	for (const auto& pair: insn_to_idx_map) {
		if (pair.first == insn) return pair.second;
	}
	throw std::runtime_error{std::format("Unknown instruction: {}", insn)};
}

static size_t sort_key(const char insn) {
	size_t result = insn_to_idx(insn);
	if (result == 0) result = 6;
	return result;
}

namespace aoc::day2 {
	size_t part1(std::any input) {
		const std::string_view str = std::any_cast<std::string_view>(input);
		size_t result = 0;

		for (const char c: str | isspace_filter()) {
			long idx = static_cast<long>(insn_to_idx(c));
			long step = idx - static_cast<long>(result % insn_to_idx_map.size());
			if (step > 0) result += static_cast<size_t>(step);
			else result += static_cast<size_t>(static_cast<long>(insn_to_idx_map.size()) + step);
		}

		return result;
	}

	size_t part2(std::any input) {
		const std::string_view str = std::any_cast<std::string_view>(input);
		std::string s{str};
		strip(s);
		std::sort(s.begin(), s.end(), [](auto one, auto two) {
			return sort_key(one) > sort_key(two);
		});

		std::println("Sorted input: {}", s);

		return part1(std::any {std::string_view{s}});
	}
}