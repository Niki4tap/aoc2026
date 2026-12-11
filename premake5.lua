workspace "default"
	configurations { "Debug", "Release" }
	location "build/"

project "aoc2026"
	kind "ConsoleApp"
	language "C++"
	toolset "gcc"
	cppdialect "C++26"
	files { "**.hpp", "**.cpp" }
	targetdir "build/%{cfg.buildcfg}"
	objdir "build/%{cfg.buildcfg}"

	buildoptions { "-freflection" }
	enablewarnings { "all", "extra", "pedantic", "conversion" }
	fatalwarnings { "All" }

	links { "curl" }

	filter "configurations:Debug"
		sanitize { "UndefinedBehavior", "Address" }
		defines { "DEBUG" }
		symbols "On"

	filter "configurations:Release"
		defines { "NDEBUG" }
		optimize "Speed"
