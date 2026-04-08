add_executable(chip8_tests test_opcodes.cpp)
target_link_libraries(chip8_tests PRIVATE chip8_lib)

# doctest is header-only, just needs the include path
target_include_directories(chip8_tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})

# Register with CTest so `ctest` discovers the test binary
enable_testing()
add_test(NAME chip8_tests COMMAND chip8_tests)
