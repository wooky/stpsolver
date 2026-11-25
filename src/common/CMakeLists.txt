add_library(${PROJECT_NAME}-common INTERFACE
  # "${CMAKE_CURRENT_SOURCE_DIR}/circbuf.c"
)
target_include_directories(${PROJECT_NAME}-common INTERFACE
  "${CMAKE_CURRENT_SOURCE_DIR}"
)
