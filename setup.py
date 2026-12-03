# if I hear ONE more thing about setup.py being deprecated I'm gonna nuke python forums

from setuptools import Extension, setup
from Cython.Build import cythonize

from sys import argv

days = [ 1, 2, 3 ]

debug = "--debug" in argv

options = {
		"wraparound": debug,
		"boundscheck": debug,
		"overflowcheck": debug,
		"infer_types": True,
		"language_level": "3str"
}

setup(
	name = "aoc2026",
	packages = [
		"aoc2026",
	],
	package_dir = { "aoc2026": "src" },
	package_data = { "aoc2026": ["__main__.py"] },
	ext_modules = cythonize([
		Extension("aoc2026.runner", ["src/runner/*.py"]),
		*(Extension(f"aoc2026.d{n}", [f"src/d{n}/*.py"]) for n in days)
	], compiler_directives = options)
)
