#include <meta>
#include <print>
#include <format>
#include <span>
#include <cstddef>
#include <cstring>

#include "solution_target.hpp"
#include "solutions/runner.hpp"

int main(int argc, char* argv[], char* envp[]) {
	(void)envp;

	const auto args = std::span { argv, static_cast<size_t>(argc) };
	SolutionTarget target = {};

	for (const auto arg: args) {
		if (arg[0] == 'd') {
			char* endptr = nullptr;
			target.day = std::strtoul(arg+1, &endptr, 10);
			if (endptr == nullptr) continue;
			if (*endptr == 'p') {
				target.part = std::strtoul(endptr+1, nullptr, 10);
			}
		}
	}

	if (target.day == 0) {
		std::println("nothing to do, no day specified");
		return -1;
	} else {
		std::println("running day {}, {}", target.day, target.part_as_display_string());
	}

	run_solution(target);

	return 0;
}