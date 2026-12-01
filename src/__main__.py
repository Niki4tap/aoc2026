# this file isn't cython!
from .runner import run_day

from typing import Self
import argparse
from dataclasses import dataclass

@dataclass
class SolutionTarget:
	day: int | None = None
	part: int | None = None

	@classmethod
	def parse(cls: type[Self], s: str) -> Self:
		d = None
		p = None

		d_pos = s.find("d")
		p_pos = s.find("p")

		if d_pos == -1:
			raise RuntimeError(f"cannot parse as solution target: {s}")
		if p_pos == -1:
			d = int(s[d_pos+1:])
		else:
			d = int(s[d_pos+1:p_pos])
			p = int(s[p_pos+1:])

		return cls(d, p)

parser = argparse.ArgumentParser(
	prog = "aoc2026",
	description = "Advent of code 2026 utility tool",
)

parser.add_argument("solution", action = "store", type = SolutionTarget.parse)
parser.add_argument("--offline", action = "store_true")
parser.add_argument("--test-input", action = "store_true")

args = parser.parse_args()

run_day(
	args.solution.day,
	args.solution.part or 0,
	offline = args.offline,
	test_input = args.test_input)
