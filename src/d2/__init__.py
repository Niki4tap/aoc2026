import cython

insn_to_idx: dict[cython.char, cython.uint] = {
	ord('r'): 0,
	ord('o'): 1,
	ord('y'): 2,
	ord('g'): 3,
	ord('b'): 4,
	ord('v'): 5
}

def sort_key(s: str) -> cython.uint:
	return (insn_to_idx[ord(s)] or 6) ** -1

l: cython.uint = len(insn_to_idx)

def part1(input: str) -> cython.uint:
	input = input.strip()
	result: cython.uint = 0
	print(input)

	c: cython.char
	for c in input:
		idx: cython.uint = insn_to_idx[c]
		prev_result: cython.uint = result
		step: cython.int = idx - (result % l)
		if step > 0:
			result += step
		else:
			result += (l + step)
		print(f"{idx}: {prev_result} -> {result}")

	return result

def part2(input: str) -> cython.uint:
	s = ''.join(sorted(input, key = sort_key))
	print(s)

	return part1(s)