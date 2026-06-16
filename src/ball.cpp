#include "ball.hpp"
#include <cmath> //needed for std std::absolute()

int updateBall(Ball& ball, float& currentSpeed) {
    ball.shape.move(sf::Vector2f(ball.dx, ball.dy));

    sf::Vector2f pos = ball.shape.getPosition();

    if (pos.y <= 0) {
        ball.shape.setPosition(sf::Vector2f(pos.x, 0));
        ball.dy = std::abs(ball.dy);
    } else if (pos.y + BALL_SIZE >= SCREEN_HEIGHT) {
        // +BALL_SIZE because pos.y is the top-left corner — the bottom edge is pos.y + BALL_SIZE
        ball.shape.setPosition(sf::Vector2f(pos.x, SCREEN_HEIGHT - BALL_SIZE));
        ball.dy = -std::abs(ball.dy);
    }

    pos = ball.shape.getPosition();

    if (pos.x + BALL_SIZE <= 0) return 2;
    if (pos.x >= SCREEN_WIDTH)  return 1;

    return 0;
}

bool checkPaddleCollision(Ball& ball, Paddle& paddle, float& currentSpeed) {
    sf::FloatRect ballBounds   = ball.shape.getGlobalBounds();
    sf::FloatRect paddleBounds = paddle.shape.getGlobalBounds();

    // findIntersection() is the SFML 3 replacement for intersects(), returns std::optional
    if (!ballBounds.findIntersection(paddleBounds).has_value())
        return false;

    currentSpeed += BALL_SPEED_INCREASE;

    // Push ball outside the paddle to prevent it getting stuck inside on consecutive frames
    if (ball.dx > 0) {
        ball.shape.setPosition(sf::Vector2f(paddleBounds.position.x - BALL_SIZE, ball.shape.getPosition().y));
        ball.dx = -currentSpeed;
    } else {
        ball.shape.setPosition(sf::Vector2f(paddleBounds.position.x + paddleBounds.size.x, ball.shape.getPosition().y));
        ball.dx = currentSpeed;
    }

    float ballCenterY = ballBounds.position.y + ballBounds.size.y / 2.0f;
    float relativeHit = (ballCenterY - paddleBounds.position.y) / PADDLE_HEIGHT;

    if (relativeHit < 0.33f)      ball.dy = -currentSpeed;
    else if (relativeHit > 0.66f) ball.dy =  currentSpeed;

    return true;
}