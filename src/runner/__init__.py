import cython
import importlib
import requests
import os
from pathlib import Path

@cython.ccall
def dl_input(day: cython.uint) -> None:
	output = requests.get(
		f"https://adventofcode.com/2026/day/{day}/input",
		cookies = { "session": os.environ.get("AOC_COOKIE") }
	).text
	
	with open(f"inputs/d{day}.txt", "wt") as f:
		f.write(output)

@cython.ccall
def run_day(
	day: cython.uint,
	part: cython.uint = 0,
	*,
	offline: cython.bint = False,
	test_input: cython.bint = False
) -> None:
	p: Path
	if test_input:
		p = Path(f"inputs/test-d{day}.txt")
	else:
		p = Path(f"inputs/d{day}.txt")
	contents: object

	if not p.exists() and not test_input:
		dl_input(day)
	with open(p) as f:
		contents = f.read()

	module = importlib.import_module(f"aoc2026.d{day}")

	print(f"Day {day}:")
	if hasattr(module, "parse"):
		print("parsing...", end = "")
		contents = module.parse(contents)
		print(" done!")
	if (part == 0 or part == 1) and hasattr(module, "part1"):
		print_part(1, module.part1(contents))
	if (part == 0 or part == 2) and hasattr(module, "part2"):
		print_part(2, module.part2(contents))

@cython.cfunc
def print_part(part: cython.uint, result: object) -> None:
	print(f"	Part {part}: {result}")
