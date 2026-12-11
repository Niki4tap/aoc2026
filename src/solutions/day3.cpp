#include "day3.hpp"

#include <any>
#include <optional>
#include <print>
#include <algorithm>
#include <format>
#include <set>
#include "../utils.hpp"

struct Input {
	const std::string_view str;
	size_t width;
	size_t height;
};

struct Point {
	size_t x;
	size_t y;

	constexpr auto operator<=>(const Point&) const noexcept = default;
};

template<>
struct std::hash<Point> {
	std::size_t operator()(const Point& p) const noexcept {
		return p.x ^ (p.y + 0x9e3779b9 + (p.x<<6) + (p.x>>2));
	}
};

template<>
struct std::formatter<Point>: std::formatter<std::string> {
	auto format(Point p, format_context& ctx) const {
		return formatter<string>::format(
			std::format("{{x: {}, y: {}}}", p.x, p.y),
		ctx);
	}
};

static inline char deref_point(Input input, Point point) {
	return input.str[point.y * (input.width + 1) + point.x];
}

static bool try_square(
	Input input,
	Point origin,
	size_t offset
) {
	if (deref_point(input, Point {origin.x - offset, origin.y}) == '.') return false;
	if (deref_point(input, Point {origin.x, origin.y - offset}) == '.') return false;
	if (deref_point(input, Point {origin.x - offset, origin.y - offset}) == '.') return false;
	
	return true;
}

class AllSquarePointPermutations {
	size_t iteration_variable;
	Point origin;
	size_t offset;
public:
	AllSquarePointPermutations(Point origin, size_t offset) {
		iteration_variable = 0;
		this->origin = origin;
		this->offset = offset;
	}

	std::optional<std::array<Point, 4>> next() noexcept {
		if (iteration_variable > offset) return std::nullopt;

		const std::array result = {
			// top left -> top right
			Point {origin.x + iteration_variable, origin.y },
			// top right -> bottom right
			Point {origin.x + offset, origin.y + iteration_variable },
			// bottom left -> top left
			Point {origin.x, origin.y + offset - iteration_variable },
			// bottom right -> bottom left
			Point {origin.x + offset - iteration_variable, origin.y + offset }
		};

		iteration_variable++;

		return std::optional{result};
	}
};

static size_t hunt_them_squares(
	Input in,
	Point origin,
	size_t offset,
	std::set<size_t>& seen
) {
	size_t result = 0;
	auto iterator = AllSquarePointPermutations {origin, offset};
	
	while (true) {
		auto next = iterator.next();
		if (!next) return result;
		auto points = *next;
		bool ok = true;

		for (const auto point: points) {
			if (deref_point(in, point) == '.') {
				ok = false;
				break;
			}
		}

		if (ok) {
			size_t hash = 0;
			// this is kinda stupid, and can probably be avoided, but I messed around with hash
			// functions for like 30 minutes and couldn't get it to work, so sorting it is
			std::sort(points.begin(), points.end());
			hash ^= std::hash<Point>{}(points[0]) + 0x9e3779b9 + (hash<<6) + (hash>>2);
			hash ^= std::hash<Point>{}(points[1]) + 0x9e3779b9 + (hash<<6) + (hash>>2);
			hash ^= std::hash<Point>{}(points[2]) + 0x9e3779b9 + (hash<<6) + (hash>>2);
			hash ^= std::hash<Point>{}(points[3]) + 0x9e3779b9 + (hash<<6) + (hash>>2);
			
			if (seen.contains(hash)) continue;
			seen.insert(hash);
			std::print("sq: ");
			for (const auto point: points) std::print("{} ", point);
			std::print("hash: {}", hash);
			std::println();
			result++;
		}
	}
}

namespace aoc::day3 {
	std::any parse(const std::string_view input) {
		const std::string_view str = std::any_cast<std::string_view>(input);
		const auto in = Input {
			str,
			static_cast<size_t>(std::ranges::find(str.begin(), str.end(), '\n') - str.begin()),
			static_cast<size_t>(std::ranges::count(str.begin(), str.end(), '\n'))
		};

		std::println("{}x{}", in.width, in.height);

		return std::any{in};
	}
	
	size_t part1(std::any input) {
		const Input in = std::any_cast<Input>(input);
		size_t result = 0;

		for (size_t x = 0; x < in.width; x++) {
			for (size_t y = 0; y < in.height; y++) {
				const auto p = Point {x, y};
				if (deref_point(in, p) != '#') continue;
				for (size_t offset = 1; offset < std::min(x, y) + 1; offset++) {
					if (try_square(in, p, offset)) result++;
				}
			}
		}

		return result;
	}

	size_t part2(std::any input) {
		const Input in = std::any_cast<Input>(input);
		size_t result = 0;
		std::set<size_t> seen{};

		for (size_t x = 0; x < in.width; x++) {
			for (size_t y = 0; y < in.height; y++) {
				const auto p = Point {x, y};
				for (size_t offset = 1; offset < std::min(in.width - x, in.height - y); offset++) {
					result += hunt_them_squares(in, p, offset, seen);
				}
			}
		}

		return result;
	}
}