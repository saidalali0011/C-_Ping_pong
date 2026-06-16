#ifndef PADDLE_HPP
#define PADDLE_HPP

#include "game.hpp"

/// @brief Moves a paddle up or down by its speed value,
///        clamped so it never goes outside the screen boundaries.
/// @param paddle    Reference to the Paddle to move — position is modified directly.
/// @param direction -1 to move up, +1 to move down.
///                  Multiplied by paddle.speed to get the actual pixel movement.
void movePaddle(Paddle& paddle, int direction);

/// @brief Moves the AI paddle automatically to track the ball's vertical position.
///
/// The paddle is divided into three vertical zones:
/// - Top third    (relativePos < 1/3): ball is above → AI moves UP
/// - Middle third (relativePos 1/3 to 2/3): ball is centered → AI stays still
/// - Bottom third (relativePos > 2/3): ball is below → AI moves DOWN
///
/// The middle dead zone makes the AI imperfect and the game winnable by a human player.
///
/// @param aiPaddle Reference to the AI-controlled Paddle — position is modified.
/// @param ball     Const reference to the Ball — only read to get its position, never modified.
void updateAIPaddle(Paddle& aiPaddle, const Ball& ball);

#endif