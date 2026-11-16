cmake_minimum_required(VERSION 3.18)
project(netsolver LANGUAGES C)

add_executable(${PROJECT_NAME}
  "${CMAKE_CURRENT_SOURCE_DIR}/src/argparser.c"
  "${CMAKE_CURRENT_SOURCE_DIR}/src/circbuf.c"
  "${CMAKE_CURRENT_SOURCE_DIR}/src/main.c"
  "${CMAKE_CURRENT_SOURCE_DIR}/src/solver.c"
)
# TODO support other compilers
target_compile_options(${PROJECT_NAME} PRIVATE
  -Wall -Wextra -Wpedantic -Werror
)
