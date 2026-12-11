set -xeuo pipefail

premake5 ninja
cd build
ninja Release
cd ..
build/Release/aoc2026 $@
