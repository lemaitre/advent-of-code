cmake_minimum_required(VERSION 3.25)
project(aoc-2026 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
  set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

add_compile_options(-Wall -Wextra -Wpedantic -Wconversion -Wsign-conversion)
# Bounds checks on std::array/std::vector operator[] (libstdc++), Debug only
add_compile_definitions($<$<CONFIG:Debug>:_GLIBCXX_ASSERTIONS>)

# Every day-XX/part-Y.cpp becomes the executable build/day-XX/part-Y
file(GLOB days LIST_DIRECTORIES true CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/day-*")
foreach(day_dir IN LISTS days)
  if(NOT IS_DIRECTORY "${day_dir}")
    continue()
  endif()
  get_filename_component(day "${day_dir}" NAME)
  file(GLOB parts CONFIGURE_DEPENDS "${day_dir}/part-*.cpp")
  foreach(src IN LISTS parts)
    get_filename_component(part "${src}" NAME_WE)
    set(target "${day}-${part}")
    add_executable(${target} "${src}")
    set_target_properties(${target} PROPERTIES
      OUTPUT_NAME "${part}"
      RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/${day}")
  endforeach()
endforeach()
