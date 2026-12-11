#pragma once

#include <format>
#include <string>
#include <cstddef>

struct SolutionTarget {
	size_t day;
	size_t part;

	constexpr auto operator<=>(const SolutionTarget&) const noexcept = default;

	inline std::string part_as_display_string() const noexcept {
		std::string part_display_string;

		if (part == 0) {
			part_display_string = "both parts";
		} else {
			part_display_string = std::format("part {}", part);
		}

		return part_display_string;
	}

	inline constexpr bool includes(const SolutionTarget& other) const noexcept {
		if (day != other.day) return false;
		if (part != 0 && part != other.part) return false;

		return true;
	}
};