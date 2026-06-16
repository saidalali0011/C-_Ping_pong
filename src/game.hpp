#ifndef GAME_HPP
#define GAME_HPP

#include <SFML/Graphics.hpp>
#include <cstdlib>

const int   SCREEN_WIDTH        = 800;
const int   SCREEN_HEIGHT       = 600;
const int   PADDLE_WIDTH        = 15;
const int   PADDLE_HEIGHT       = 90;
const int   PADDLE_SPEED        = 8;
const int   AI_PADDLE_SPEED     = 5;
const int   BALL_SIZE           = 15;
const float BALL_START_SPEED    = 3.0f;  // f suffix means float (32-bit) not double (64-bit) — required by SFML and avoids compiler warnings
const float BALL_SPEED_INCREASE = 0.2f;
const int   SCORE_TO_WIN        = 7;
const int   FLASH_FRAMES        = 25;

const sf::Color BG_COLOR(20, 20, 80);

/// @brief Tracks which screen is currently being displayed.
enum class GameState {
    WAITING,   ///< Start/menu screen — player chooses the game mode
    PLAYING,   ///< Game is running — ball and paddles are active
    GAME_OVER  ///< Game has ended — a winner has been determined
};

/// @brief Determines whether the right paddle is controlled by AI or a second human player.
enum class GameMode {
    VS_COMPUTER, ///< Right paddle is AI-controlled
    VS_PLAYER    ///< Right paddle is controlled by Player 2
};

/// @brief Represents a single paddle, either for a human player or the AI.
struct Paddle {
    sf::RectangleShape shape; ///< The visual rectangle drawn on screen
    float speed;              ///< Movement speed in pixels per frame
    int   score;              ///< Current score for this paddle
    bool  isAI;               ///< True if this paddle is controlled by the AI

    /// @brief Creates a paddle at the given position with the given color and speed.
    /// @param x     Horizontal position in pixels
    /// @param y     Vertical position in pixels
    /// @param color Fill color of the paddle rectangle
    /// @param ai    True if this paddle is AI-controlled, false for human
    /// @param spd   Movement speed in pixels per frame
    Paddle(float x, float y, sf::Color color, bool ai, float spd) {
        shape.setSize(sf::Vector2f(PADDLE_WIDTH, PADDLE_HEIGHT));
        shape.setPosition(sf::Vector2f(x, y));
        shape.setFillColor(color);
        speed = spd;
        score = 0;
        isAI  = ai;
    }
};

/// @brief Represents the ball — its visual shape and velocity.
struct Ball {
    sf::RectangleShape shape; ///< The visual square drawn on screen
    float dx; ///< Horizontal velocity in pixels per frame — positive = right, negative = left
    float dy; ///< Vertical velocity in pixels per frame — positive = down, negative = up

    /// @brief Creates the ball and places it at the center of the screen.
    /// @param startSpeed Initial speed applied to both horizontal and vertical directions
    Ball(float startSpeed) {
        shape.setSize(sf::Vector2f(BALL_SIZE, BALL_SIZE));
        shape.setFillColor(sf::Color::White);
        reset(startSpeed);
    }

    /// @brief Resets the ball to the screen center with a randomly chosen direction.
    /// @param startSpeed The speed to apply after reset
    void reset(float startSpeed) {
        shape.setPosition(sf::Vector2f(
            SCREEN_WIDTH  / 2.0f - BALL_SIZE / 2.0f,
            SCREEN_HEIGHT / 2.0f - BALL_SIZE / 2.0f
        ));
        // rand() % 2 returns 0 or 1 — used to randomly pick left/right and up/down
        dx = (rand() % 2 == 0) ? startSpeed : -startSpeed;
        dy = (rand() % 2 == 0) ? startSpeed : -startSpeed;
    }
};

#endif