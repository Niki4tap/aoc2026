from typing import Self

import cython

from cython.cimports.libc.stdio import puts

Input = cython.struct(
	bytes = cython.p_uchar,
	width = cython.uint,
	height = cython.uint
)

Point = cython.struct(
	x = cython.uint,
	y = cython.uint
)

@cython.cfunc
def point_to_char(input: Input, point: Point) -> cython.uchar:
	return input.bytes[point.y * (input.width + 1) + point.x]

@cython.ccall
def parse(input: str) -> Input:
	w: cython.uint = input.find('\n')

	parsed: Input = Input(
		bytes = input.encode("UTF-8"),
		width = w,
		height = input.count('\n')
	)

	print(f"w: {parsed.width}, h: {parsed.height}")
	puts(cython.cast(cython.p_const_char, parsed.bytes))
	return parsed

# part1 does checking in reverse order
@cython.cfunc
def try_square(
	input: Input,
	origin: Point,
	x_offset: cython.uint,
	y_offset: cython.uint
) -> cython.bint:
	# left
	c1: cython.uchar = point_to_char(input, Point(x = origin.x - x_offset, y = origin.y))
	if c1 == b'.': return False

	# top
	c2: cython.uchar = point_to_char(input, Point(x = origin.x, y = origin.y - y_offset))
	if c2 == b'.': return False

	# corner
	c3: cython.uchar = point_to_char(input, Point(x = origin.x - x_offset, y = origin.y - y_offset))
	if c3 == b'.': return False

	return True

@cython.ccall
def part1(input: Input) -> cython.uint:
	result: cython.uint = 0

	for x in range(input.width):
		for y in range(input.height):
			p: Point = Point(x = x, y = y)
			if point_to_char(input, p) == b'#':
				for off in range(1, min(x, y) + 1):
					if try_square(input, p, off, off):
						print(f"sq: {p} {off}")
						result += 1

	return result

# part2 does it as you'd expect
@cython.cclass
class AllSquarePointPermutations:
	iter: cython.uint
	origin: Point
	offset: cython.uint

	def __init__(self: Self, origin: Point, offset: cython.uint) -> None:
		self.iter = 0
		self.origin = origin
		self.offset = offset
	
	def __next__(self: Self) -> Point[4]:
		if self.iter > self.offset: raise StopIteration()

		result: Point[4] = [
			# top left -> top right
			Point(self.origin.x + self.iter, self.origin.y),
			# top right -> bottom right
			Point(self.origin.x + self.offset, self.origin.y + self.iter),
			# bottom left -> top left
			Point(self.origin.x, self.origin.y + self.offset - self.iter),
			# bottom right -> bottom left
			Point(self.origin.x + self.offset - self.iter, self.origin.y + self.offset)
		]

		self.iter += 1
		return result
	
	def __iter__(self: Self) -> Self:
		return self

@cython.cfunc
def helper(d: dict) -> tuple[cython.uint, cython.uint]: return tuple(d.values())

@cython.cfunc
def hunt_them_squares(
	input: Input,
	origin: Point,
	offset: cython.uint,
	seen: set
) -> cython.uint:
	result: cython.uint = 0
	iter: AllSquarePointPermutations = AllSquarePointPermutations(origin, offset)

	for points in iter:
		ok: cython.bint = True
		for point in points:
			if point_to_char(input, point) == b'.':
				ok = False
				break
		if ok:
			t: tuple[tuple[cython.uint, cython.uint], tuple[cython.uint, cython.uint], tuple[cython.uint, cython.uint], tuple[cython.uint, cython.uint]] = tuple(sorted(map(helper, points)))
			if t in seen: continue
			seen.add(t)
			print(f"sq: {points}")
			result += 1

	return result

@cython.ccall
def part2(input: Input) -> cython.uint:
	result: cython.uint = 0

	seen: set = set()
	for x in range(input.width):
		for y in range(input.height):
			p: Point = Point(x = x, y = y)
			for off in range(1, min(input.width - x, input.height - y)):
				result += hunt_them_squares(input, p, off, seen)

	return result