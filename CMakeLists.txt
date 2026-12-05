cmake_minimum_required(VERSION 4.0)
project(advent2026 LANGUAGES C)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

function(common_config target)
	set_target_properties("${target}" PROPERTIES
		C_STANDARD 23
		C_STANDARD_REQUIRED ON
	)
endfunction()

add_subdirectory(day1)
add_subdirectory(day2)
add_subdirectory(day3)
add_subdirectory(day4)
