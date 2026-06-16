# ── SFML path (same variable pattern as root) ─────
set(SFML_ROOT "${CMAKE_SOURCE_DIR}/libs/SFML-3.0.2-windows-gcc-14.2.0-mingw-64-bit")

# ── Test executable ───
add_executable(pong_tests
    test_paddle.cpp
    ../src/paddle.cpp
    ../src/ball.cpp
)

target_include_directories(pong_tests PRIVATE
    ../src
    "${SFML_ROOT}/include"
    "${CMAKE_CURRENT_SOURCE_DIR}/doctest-master"
)

target_link_directories(pong_tests PRIVATE
    "${SFML_ROOT}/lib"
)

target_link_libraries(pong_tests
    sfml-graphics
    sfml-window
    sfml-system
)

add_test(NAME PaddleTests COMMAND pong_tests)