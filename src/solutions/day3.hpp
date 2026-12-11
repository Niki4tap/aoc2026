#pragma once

#include <any>
#include <cstddef>

#include "../solution_target.hpp"

namespace aoc::day3 {
	[[=SolutionTarget{ 3, 0 }]]
	std::any parse(const std::string_view);
	[[=SolutionTarget{ 3, 1 }]]
	size_t part1(std::any);
	[[=SolutionTarget{ 3, 2 }]]
	size_t part2(std::any);
}