#ifndef BALL_HPP
#define BALL_HPP

#include "game.hpp" //contains  Ball structure , Paddle structure , Constants

/// @brief Moves the ball one frame, bounces it off top/bottom walls,
///        and detects if the ball left the screen for scoring.
/// @param ball         Reference to the Ball — position and velocity are modified.
/// @param currentSpeed Reference to current speed — passed for consistency, not modified here.
/// @return 0 if ball is still in play,
///         1 if Player 1 scored (ball exited right side),
///         2 if Player 2/AI scored (ball exited left side).
int updateBall(Ball& ball, float& currentSpeed);

/// @brief Checks if the ball overlaps a paddle and handles the collision:
///        pushes ball out, reverses horizontal direction, increases speed,
///        and adjusts vertical angle based on where the ball hit.
/// @param ball         Reference to the Ball — position and velocity are modified on hit.
/// @param paddle       Reference to the Paddle — read to get collision bounds.
/// @param currentSpeed Reference to current speed — increased by BALL_SPEED_INCREASE on each hit.
/// @return true if a collision occurred and was handled, false otherwise.
bool checkPaddleCollision(Ball& ball, Paddle& paddle, float& currentSpeed);

#endif