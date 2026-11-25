cmake_minimum_required(VERSION 3.18)
project(stpsolver LANGUAGES C)

# TODO support other compilers
add_compile_options(
  -Wall -Wextra -Wpedantic -Werror -std=gnu2x
)

add_subdirectory("${CMAKE_CURRENT_SOURCE_DIR}/src/common")
add_subdirectory("${CMAKE_CURRENT_SOURCE_DIR}/src/net")
add_subdirectory("${CMAKE_CURRENT_SOURCE_DIR}/src/signpost")
