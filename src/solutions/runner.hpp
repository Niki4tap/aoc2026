#pragma once

#include <meta>
#include <format>
#include <optional>
#include <print>
#include <any>
#include <chrono>
#include <filesystem>
#include <sstream>
#include <fstream>
#include <ostream>
#include <cstddef>

#include <curl/curl.h>

#include "../solution_target.hpp"

#include "day1.hpp"
#include "day2.hpp"
#include "day3.hpp"

namespace fs = std::filesystem;

inline size_t writer(const char* data, size_t size, size_t nmemb, std::ostream* userdata[2]) {
	(void)size;

	userdata[0]->write(data, static_cast<long>(nmemb));
	userdata[1]->write(data, static_cast<long>(nmemb));

	return nmemb;
}

inline std::string read_or_download_input(size_t day) {
	const fs::path p{std::format("inputs/day{}.txt", day)};

	// try to read it, if we already have it
	if (fs::exists(p)) {
		std::ifstream f(p, std::ios::in | std::ios::binary);
		const auto size = fs::file_size(p);
		std::string output = std::string(size, '\0');
		f.read(output.data(), static_cast<long>(size));
		return output;
	}

	// download if not..
	std::println("Downloading input for day {}...", day);
	auto* curl = curl_easy_init();
	if (!curl) throw std::runtime_error {"Cannot initialize libcurl"};

	auto out = std::ostringstream{};
	auto f = std::ofstream(p, std::ios::binary);
	std::ostream* userdata[2] = {&out, &f};
	curl_easy_setopt(curl, CURLOPT_WRITEDATA, userdata);
	curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, writer);

	const std::string url = std::format("https://adventofcode.com/2026/day/{}/input", day);
	curl_easy_setopt(curl, CURLOPT_URL, url.data());

	const char* env_var = getenv("AOC_COOKIE");
	if (!env_var) throw std::runtime_error {"`AOC_COOKIE` isn't set, cannot download input"};
	const std::string cookie = std::format("session={}", env_var);
	curl_easy_setopt(curl, CURLOPT_COOKIE, cookie.data());

	const CURLcode result = curl_easy_perform(curl);

	if (result != CURLE_OK) throw std::runtime_error {std::format("Couldn't download the input: {}", curl_easy_strerror(result))};

	curl_easy_cleanup(curl);

	return out.str();
}

template<std::meta::info m>
inline std::tuple<
	std::optional<std::tuple<std::any(*)(const std::string_view), const char*>>,
	std::vector<std::tuple<SolutionTarget, size_t(*)(std::any), const char*>>
> search_functions(SolutionTarget target) {
	std::optional<std::tuple<std::any(*)(const std::string_view), const char*>> parse_func;
	std::vector<std::tuple<SolutionTarget, size_t(*)(std::any), const char*>> collected_functions{};

	constexpr static auto members = std::define_static_array(std::meta::members_of(m, std::meta::access_context::unchecked()));
	template for (constexpr auto member: members) {
		if constexpr (std::meta::is_namespace(member)) {
			const auto [parse, funcs] = search_functions<member>(target);
			if (parse) parse_func = parse;
			if (funcs.size() != 0) {
				collected_functions = funcs;
			}
		} else {
			constexpr auto annotations = std::define_static_array(std::meta::annotations_of_with_type(member, ^^SolutionTarget));
			if constexpr (annotations.size() != 1) continue;
			constexpr SolutionTarget annotation = std::meta::extract<SolutionTarget>(annotations[0]);

			if constexpr (annotation.part == 0) {
				if (target.day == annotation.day) {
					parse_func = std::make_optional(std::make_tuple(
						[: member :],
						std::define_static_string(std::meta::display_string_of(member))
					));
				}
			} else if constexpr (annotation.part != 0) {
				if (target.includes(annotation)) {
					collected_functions.push_back(std::make_tuple(
						annotation,
						&[: member :],
						std::define_static_string(std::meta::display_string_of(member))
					));
				}
			}
		}
	}

	return std::make_tuple(parse_func, collected_functions);
}

inline void run_solution(SolutionTarget target) {
	const auto [parse_func, collected_functions] = search_functions<^^aoc>(target);

	std::string input = read_or_download_input(target.day);
	std::any real_input = std::string_view(input);
	if (parse_func) {
		const auto [f, name] = *parse_func;
		std::println("Running parser for day {} ({})", target.day, name);
		const auto start = std::chrono::high_resolution_clock::now();
		real_input = (*f)(std::string_view{input});
		const auto end = std::chrono::high_resolution_clock::now();
		const auto delta = end - start;
		std::println("Took {}, input parsed", delta);
	}

	for (const auto& [current_target, solution, name]: collected_functions) {
		std::println("Running day {} part {} ({})", current_target.day, current_target.part, name);
		const auto start = std::chrono::high_resolution_clock::now();
		const auto result = solution(real_input);
		const auto end = std::chrono::high_resolution_clock::now();
		const auto delta = end - start;
		std::println("\nTook {}, result: {}", delta, result);
	}
}