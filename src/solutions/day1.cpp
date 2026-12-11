#include "day1.hpp"
#include <vector>
#include <algorithm>
#include <print>
#include <ranges>
#include <string_view>
#include <unordered_map>

namespace aoc::day1 {
	size_t part1(std::any input) {
		const std::string_view str = std::any_cast<std::string_view>(input);
		std::unordered_map<std::string_view, size_t> freqs{};

		for (
			const auto& s: str
				| std::ranges::views::split('\n')
		) {
			const auto key = std::string_view{s};
			if (key.empty()) continue;
			++freqs[key];
		}

		std::vector<std::pair<std::string_view, size_t>> pairs{};
		pairs.assign(freqs.begin(), freqs.end());
		std::sort(pairs.begin(), pairs.end(), [](auto one, auto two) { return one.second > two.second; });

		size_t result = 1;

		std::println("Most frequent:");
		std::ranges::for_each(
			pairs
			| std::ranges::views::take(3),
			[&result](auto it) {
				std::println("{}", it.first);
				result *= std::strtoul(it.first.data(), nullptr, 10);
			}
		);

		return result;
	}

	size_t part2(std::any input) {
		const std::string_view str = std::any_cast<std::string_view>(input);
		std::unordered_map<std::string_view, size_t> freqs{};

		for (
			const auto& s: str
				| std::ranges::views::split('\n')
		) {
			const auto key = std::string_view{s};
			if (key.empty()) continue;
			++freqs[key];
		}

		std::vector<std::pair<std::string_view, size_t>> pairs{};
		pairs.assign(freqs.begin(), freqs.end());
		std::sort(pairs.begin(), pairs.end(), [](auto one, auto two) { return one.second < two.second; });

		size_t result = 1;

		std::println("Least frequent:");
		std::ranges::for_each(
			pairs
			| std::ranges::views::take(3),
			[&result](auto it) {
				std::println("{}", it.first);
				result *= std::strtoul(it.first.data(), nullptr, 10);
			}
		);

		return result;
	}
}