#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest-master/doctest/doctest.h"

#include "../src/paddle.hpp"
#include "../src/ball.hpp"
#include "../src/game.hpp"

// movePaddle tests
TEST_CASE("Paddle moves up") {
    Paddle p(50, 300, sf::Color::White, false, 10);
    movePaddle(p, -1);
    CHECK(p.shape.getPosition().y == 290);
}

TEST_CASE("Paddle moves down") {
    Paddle p(50, 300, sf::Color::White, false, 10);
    movePaddle(p, 1);
    CHECK(p.shape.getPosition().y == 310);
}

TEST_CASE("Paddle clamps at top wall") {
    Paddle p(50, 5, sf::Color::White, false, 20);
    movePaddle(p, -1);
    CHECK(p.shape.getPosition().y == 0);
}

TEST_CASE("Paddle clamps at bottom wall") {
    Paddle p(50, SCREEN_HEIGHT - PADDLE_HEIGHT - 5, sf::Color::White, false, 20);
    movePaddle(p, 1);
    CHECK(p.shape.getPosition().y == SCREEN_HEIGHT - PADDLE_HEIGHT);
}

// updateBall tests 
TEST_CASE("Ball moves horizontally each frame") {
    Ball ball(4.0f);
    float speed = 4.0f;
    ball.shape.setPosition(sf::Vector2f(400, 300));
    ball.dx = 4.0f;
    ball.dy = 0.0f;
    float oldX = ball.shape.getPosition().x;
    updateBall(ball, speed);
    CHECK(ball.shape.getPosition().x > oldX);
}

TEST_CASE("Ball bounces off top wall") {
    Ball ball(4.0f);
    float speed = 4.0f;
    ball.shape.setPosition(sf::Vector2f(400, 0));
    ball.dy = -4.0f;
    updateBall(ball, speed);
    CHECK(ball.dy > 0);
}

TEST_CASE("Ball bounces off bottom wall") {
    Ball ball(4.0f);
    float speed = 4.0f;
    ball.shape.setPosition(sf::Vector2f(400, SCREEN_HEIGHT - BALL_SIZE));
    ball.dy = 4.0f;
    updateBall(ball, speed);
    CHECK(ball.dy < 0);
}

TEST_CASE("Ball off right side returns 1") {
    Ball ball(4.0f);
    float speed = 4.0f;
    ball.shape.setPosition(sf::Vector2f(SCREEN_WIDTH, 300));
    ball.dx = 4.0f;
    CHECK(updateBall(ball, speed) == 1);
}

TEST_CASE("Ball off left side returns 2") {
    Ball ball(4.0f);
    float speed = 4.0f;
    ball.shape.setPosition(sf::Vector2f(-BALL_SIZE, 300));
    ball.dx = -4.0f;
    CHECK(updateBall(ball, speed) == 2);
}

// checkPaddleCollision tests
TEST_CASE("Ball colliding with paddle returns true and increases speed") {
    Ball ball(3.0f);
    float speed = 3.0f;
    Paddle p(100, 250, sf::Color::White, false, 8);
    ball.shape.setPosition(sf::Vector2f(100, 280));
    ball.dx = 3.0f;
    bool hit = checkPaddleCollision(ball, p, speed);
    CHECK(hit == true);
    CHECK(speed > 3.0f);
}

TEST_CASE("Ball far from paddle returns false and speed unchanged") {
    Ball ball(3.0f);
    float speed = 3.0f;
    Paddle p(100, 250, sf::Color::White, false, 8);
    ball.shape.setPosition(sf::Vector2f(500, 300));
    ball.dx = 3.0f;
    bool hit = checkPaddleCollision(ball, p, speed);
    CHECK(hit == false);
    CHECK(speed == 3.0f);
}