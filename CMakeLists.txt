cmake_minimum_required(VERSION 3.10)
project(PingPongGame)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# ── SFML path ───
# Change this if you move the libs folder
set(SFML_ROOT "${CMAKE_SOURCE_DIR}/libs/SFML-3.0.2-windows-gcc-14.2.0-mingw-64-bit")

# ── Main game executable ─
add_executable(pingpong
    src/main.cpp
    src/paddle.cpp
    src/ball.cpp
)

target_include_directories(pingpong PRIVATE
    "${SFML_ROOT}/include"
    src
)

target_link_directories(pingpong PRIVATE
    "${SFML_ROOT}/lib"
)

target_link_libraries(pingpong
    sfml-graphics
    sfml-window
    sfml-system
)

# ── Tests ───
enable_testing()
add_subdirectory(tests)