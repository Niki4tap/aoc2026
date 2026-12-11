set -xeuo pipefail

premake5 ninja
cd build
ninja Debug
cd ..
build/Debug/aoc2026 $@
