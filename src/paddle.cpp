#include "paddle.hpp"

void movePaddle(Paddle& paddle, int direction) {
    sf::Vector2f pos = paddle.shape.getPosition();
    float newY = pos.y + direction * paddle.speed;

    if (newY < 0)
        newY = 0;

    if (newY > SCREEN_HEIGHT - PADDLE_HEIGHT)
        newY = SCREEN_HEIGHT - PADDLE_HEIGHT;

    paddle.shape.setPosition(sf::Vector2f(pos.x, newY));
}

void updateAIPaddle(Paddle& aiPaddle, const Ball& ball) {
    sf::Vector2f aiPos   = aiPaddle.shape.getPosition();
    sf::Vector2f ballPos = ball.shape.getPosition();

    // Middle dead zone keeps AI imperfect — ball in center third causes no movement
    if (ballPos.y < aiPos.y + PADDLE_HEIGHT / 3)
        movePaddle(aiPaddle, -1);
    else if (ballPos.y > aiPos.y + PADDLE_HEIGHT - PADDLE_HEIGHT / 3)
        movePaddle(aiPaddle, 1);
}