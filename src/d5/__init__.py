import cython
from cython.cimports.libc.stdlib import malloc, free, atoi

Op = cython.struct(ty = cython.uint, data = cython.p_uint)

# op type
APPEND: cython.uint = 0
MULT: cython.uint = 1
DIV: cython.uint = 2
REPLACE: cython.uint = 3
OCT: cython.uint = 4
REMOVE: cython.uint = 5

@cython.cfunc
def parse_insn(line: bytes) -> Op:
	ty: cython.uint = 0
	data: cython.p_uint = cython.NULL
	repl_sign: cython.int = line.find(b"->")
	if repl_sign != -1:
		ty = REPLACE
		data = cython.cast(cython.p_uint, malloc(cython.sizeof(cython.uint) * 2))
		data[0] = atoi(line[1:repl_sign])
		data[1] = atoi(line[repl_sign+2:])
	elif line[1] == b'*':
		ty = MULT
		data = cython.cast(cython.p_uint, malloc(cython.sizeof(cython.uint)))
		data[0] = atoi(line[2:])
	elif line[1] == b'/':
		ty = DIV
		data = cython.cast(cython.p_uint, malloc(cython.sizeof(cython.uint)))
		data[0] = atoi(line[2:])
	elif line[1:-1] == b"oct":
		ty = OCT
	elif line[1:-1] == b"bksp":
		ty = REMOVE
	else:
		ty = APPEND
		data = cython.cast(cython.p_uint, malloc(cython.sizeof(cython.uint)))
		data[0] = atoi(line[1:-1])
	return Op(ty, data)

@cython.ccall
def parse(input: str) -> tuple[cython.uint, cython.size_t]:
	lines: list[bytes] = input.encode("UTF-8").split()
	l: cython.uint = len(lines)
	res: cython.pointer[Op] = cython.cast(cython.pointer[Op], malloc(cython.sizeof(Op) * l))

	for (i, line) in enumerate(lines):
		res[i] = parse_insn(line)

	return (l, cython.cast(cython.size_t, res))

@cython.cfunc
def curse(collector: set[str], current: str, ops: cython.pointer[Op], op_length: cython.uint, level: cython.int = 0) -> None:
	collector.add(current)
	if level >= 3: return

	for i in range(op_length):
		op: Op = ops[i]
		next: str
		if op.ty == APPEND:
			next = current.lstrip('0') + str(op.data[0])
		elif op.ty == MULT:
			next = str(int(current) * op.data[0])
		elif op.ty == DIV:
			next = str(int(current) // op.data[0])
		elif op.ty == REPLACE:
			fst: str = str(op.data[0])
			# if fst not in current: return
			next = current.replace(fst, str(op.data[1]))
		elif op.ty == OCT:
			next = oct(int(current))[2:]
		elif op.ty == REMOVE:
			next = current[:-1]
		else:
			raise RuntimeError("what")
		if next == "" or next == "0" or len(next) > 4 or next in collector: continue
		curse(collector, next, ops, op_length, level + 1)

	return

@cython.ccall
def part1(input: tuple[cython.uint, cython.size_t]) -> cython.uint:
	ops: cython.pointer[Op] = cython.cast(cython.pointer[Op], input[1])

	for i in range(input[0]):
		p: cython.size_t = cython.cast(cython.size_t, ops[i].data)
		pp: int = int(p)
		print(ops[i].ty, pp)
	
	collector: set[str] = set()
	curse(collector, "0", ops, input[0])

	print(sorted(collector))

	return sum(map(int, collector))

@cython.ccall
def part2(input: tuple[cython.uint, cython.size_t]) -> cython.uint:
	ops: cython.pointer[Op] = cython.cast(cython.pointer[Op], input[1])

	for i in range(input[0]):
		p: cython.size_t = cython.cast(cython.size_t, ops[i].data)
		pp: int = int(p)
		print(ops[i].ty, pp)
	
	collector: set[str] = set()
	curse(collector, "0", ops, input[0], -100_000_000)

	print(collector)

	return sum(map(int, collector))