find_package(SDL2 REQUIRED)

add_executable(chip8 main.cpp)
target_link_libraries(chip8 PRIVATE chip8_lib SDL2::SDL2)
