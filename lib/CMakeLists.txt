# Header-only library — no source files to compile.
# Consumers just need the include path.
add_library(chip8_lib INTERFACE)
target_include_directories(chip8_lib INTERFACE ${CMAKE_CURRENT_SOURCE_DIR})
