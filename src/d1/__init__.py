from functools import reduce
from collections import Counter

def part1(input: str) -> int:
	common = Counter(map(int, input.split())).most_common(3)
	print(f"Most common: {common}")
	return reduce(lambda x, y: x * y, map(lambda t: t[0], common), 1)

def part2(input: str) -> int:
	common = Counter(map(int, input.split())).most_common()[-3:]
	print(f"Least common: {common}")
	return reduce(lambda x, y: x * y, map(lambda t: t[0], common), 1)