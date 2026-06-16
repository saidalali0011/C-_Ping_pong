#include "game.hpp"
#include "paddle.hpp"
#include "ball.hpp"
#include <SFML/Graphics.hpp>
#include <iostream>
#include <stdexcept>  // exception when loading a file fails
#include <cstdlib> // C standard library for rand() and srand() functions (random)
#include <ctime>
#include <cstdint>
#include <cmath>
#include <optional>

/// @brief Draws a vertical dashed line at the horizontal center of the screen.
/// @param window Reference to the render window to draw on.
void drawDashedLine(sf::RenderWindow& window) {
    for (int y = 0; y < SCREEN_HEIGHT; y += 35) {
        sf::RectangleShape dash(sf::Vector2f(4, 20));
        // static_cast<float> needed because setPosition requires float, not int
        dash.setPosition(sf::Vector2f(SCREEN_WIDTH / 2.0f - 2, static_cast<float>(y)));
        dash.setFillColor(sf::Color(220, 220, 255, 180));
        window.draw(dash);
    }
}

/// @brief Draws a text string centered horizontally at a given vertical position.
/// @param window Reference to the render window to draw on.
/// @param font   Const reference to the loaded font — not modified.
/// @param msg    The text string to display.
/// @param size   Font size in pixels — unsigned because size cannot be negative.
/// @param color  Fill color of the text.
/// @param y      Vertical position in pixels from the top of the screen.
void drawText(sf::RenderWindow& window, const sf::Font& font,
              const std::string& msg, unsigned int size, sf::Color color, float y) {
    sf::Text text(font, msg, size);
    // (SCREEN_WIDTH - text_width) / 2 centers the text horizontally
    text.setPosition(sf::Vector2f((SCREEN_WIDTH - text.getLocalBounds().size.x) / 2.0f, y));
    text.setFillColor(color);
    window.draw(text);
}

/// @brief Draws the current score for both players centered at the top of the screen.
/// @param window Reference to the render window to draw on.
/// @param font   Const reference to the loaded font.
/// @param s1     Player 1's current score.
/// @param s2     Player 2's or Computer's current score.
/// @param mode   Current game mode — determines whether to label right side "Computer" or "Player 2".
void drawScores(sf::RenderWindow& window, const sf::Font& font,
                int s1, int s2, GameMode mode) {
    std::string name2 = (mode == GameMode::VS_COMPUTER) ? "Computer" : "Player 2";
    std::string str   = "Player 1: " + std::to_string(s1) + "    |    " + name2 + ": " + std::to_string(s2);
    sf::Text text(font, str, 26);
    text.setPosition(sf::Vector2f((SCREEN_WIDTH - text.getLocalBounds().size.x) / 2.0f, 15.0f));
    text.setFillColor(sf::Color::White);
    window.draw(text);
}

/// @brief Draws a mode selection button box with a label, highlighted if selected.
/// @param window   Reference to the render window to draw on.
/// @param font     Const reference to the loaded font.
/// @param label    Text to display inside the box (e.g. "[ 1 ]   VS Computer").
/// @param boxY     Vertical position of the box in pixels.
/// @param selected True if this box is currently highlighted (gold outline and fill).
void drawModeBox(sf::RenderWindow& window, const sf::Font& font,
                 const std::string& label, float boxY, bool selected) {
    sf::RectangleShape box(sf::Vector2f(340.0f, 60.0f));
    box.setPosition(sf::Vector2f((SCREEN_WIDTH - 340.0f) / 2.0f, boxY));
    box.setFillColor(selected ? sf::Color(255, 215, 0, 70) : sf::Color(0, 0, 0, 100)); // selected? yes: gold, transparency 70 /no: black with transparency 100
    box.setOutlineThickness(2.0f);
    box.setOutlineColor(selected ? sf::Color(255, 215, 0) : sf::Color(140, 170, 220)); // Border color: gold if selected, light blue if not selected
    window.draw(box);

    sf::Text text(font, label, 24);
    text.setPosition(sf::Vector2f((SCREEN_WIDTH - text.getLocalBounds().size.x) / 2.0f, boxY + 15.0f));
    text.setFillColor(selected ? sf::Color(255, 230, 80) : sf::Color(210, 220, 255));
    window.draw(text);
}

/// @brief Entry point — initializes all game objects and runs the main game loop.
/// @return 0 on successful exit.
int main() {
    srand(static_cast<unsigned>(time(nullptr))); // to set a time that with it we can start Seed randomly  

    sf::RenderWindow window(sf::VideoMode({SCREEN_WIDTH, SCREEN_HEIGHT}), "PING PONG  -  by SAID");
    window.setFramerateLimit(60);

    sf::Texture menuTex, gameTex; // Textures store images in GPU memory (for backgrounds)
    bool menuBGLoaded = false, gameBGLoaded = false; //continue even if images fail to load (black bg instead)

    try {
        if (!menuTex.loadFromFile("Main menu Background.png"))
            throw std::runtime_error("Main menu Background.png not found");
        menuBGLoaded = true;
    } catch (const std::runtime_error& e) {
        std::cerr << "Warning: " << e.what() << "\n"; // e.what() returns the error message string we passed to throw
    }

    try {
        if (!gameTex.loadFromFile("Playing background.png"))
            throw std::runtime_error("Playing background.png not found");
        gameBGLoaded = true;
    } catch (const std::runtime_error& e) {
        std::cerr << "Warning: " << e.what() << "\n";
    }

    sf::Font font;
    bool fontLoaded = false;
    try {
        // SFML 3 uses openFromFile() for fonts — loadFromFile() is for textures only
        if (!font.openFromFile("arial.ttf"))
            throw std::runtime_error("arial.ttf not found");
        fontLoaded = true;
    } catch (const std::runtime_error& e) {
        std::cerr << "Warning: " << e.what() << "\n";
    }

    Paddle p1(50.0f, SCREEN_HEIGHT / 2.0f - PADDLE_HEIGHT / 2.0f,
              sf::Color(0, 140, 255), false, PADDLE_SPEED);
    Paddle p2(SCREEN_WIDTH - 50.0f - PADDLE_WIDTH, SCREEN_HEIGHT / 2.0f - PADDLE_HEIGHT / 2.0f,
              sf::Color(255, 70, 70), true, AI_PADDLE_SPEED);

    p1.shape.setOutlineThickness(2.0f);
    p1.shape.setOutlineColor(sf::Color::White);
    p2.shape.setOutlineThickness(2.0f);
    p2.shape.setOutlineColor(sf::Color::White);

    Ball  ball(BALL_START_SPEED);
    float ballSpeed = BALL_START_SPEED;
    ball.shape.setFillColor(sf::Color(255, 215, 0));
    ball.shape.setOutlineThickness(1.5f);
    ball.shape.setOutlineColor(sf::Color::White);

    GameState state       = GameState::WAITING;
    GameMode  mode        = GameMode::VS_COMPUTER;
    GameMode  previewMode = GameMode::VS_COMPUTER;
    int winner = 0, flashTimer = 0, animFrame = 0;

    sf::Vector2f       demoPos(180.0f, 280.0f), demoVel(3.1f, 2.2f); //demo ball for menu sc
    sf::RectangleShape demoBall(sf::Vector2f(BALL_SIZE, BALL_SIZE));
    demoBall.setFillColor(sf::Color(255, 255, 255, 80));

    while (window.isOpen()) {

        while (const std::optional event = window.pollEvent()) { // If there's an event, event has a value; if no events, event is std::nullopt
            if (event->is<sf::Event::Closed>())
                window.close();

            if (const auto* key = event->getIf<sf::Event::KeyPressed>()) {

                if (state == GameState::WAITING) {
                    // scancode used instead of key code — works with any keyboard language layout
                    if (key->scancode == sf::Keyboard::Scancode::Num1 ||
                        key->scancode == sf::Keyboard::Scancode::Up)
                        previewMode = GameMode::VS_COMPUTER;

                    if (key->scancode == sf::Keyboard::Scancode::Num2 ||
                        key->scancode == sf::Keyboard::Scancode::Down)
                        previewMode = GameMode::VS_PLAYER;

                    if (key->scancode == sf::Keyboard::Scancode::Space ||
                        key->scancode == sf::Keyboard::Scancode::Enter) {
                        mode     = previewMode;
                        p2.isAI  = (mode == GameMode::VS_COMPUTER);
                        p2.speed = (mode == GameMode::VS_COMPUTER) ? AI_PADDLE_SPEED : PADDLE_SPEED;
                        state    = GameState::PLAYING;
                    }
                }

                if (state == GameState::GAME_OVER) {
                    if (key->scancode == sf::Keyboard::Scancode::R) {
                        p1.score = p2.score = 0;
                        ballSpeed = BALL_START_SPEED;
                        ball.reset(ballSpeed);
                        winner = flashTimer = 0;
                        state = GameState::PLAYING;
                    }
                    if (key->scancode == sf::Keyboard::Scancode::M) {
                        p1.score = p2.score = 0;
                        ballSpeed = BALL_START_SPEED;
                        ball.reset(ballSpeed);
                        winner = flashTimer = 0;
                        state = GameState::WAITING;
                    }
                }
            }
        }

        animFrame = (animFrame + 1) % 120;

        if (state == GameState::WAITING) {
            demoPos += demoVel;
            if (demoPos.x <= 0 || demoPos.x + BALL_SIZE >= SCREEN_WIDTH)  demoVel.x = -demoVel.x;
            if (demoPos.y <= 0 || demoPos.y + BALL_SIZE >= SCREEN_HEIGHT) demoVel.y = -demoVel.y;
            demoBall.setPosition(demoPos);
        }

        if (state == GameState::PLAYING) {
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Scancode::W)) movePaddle(p1, -1);
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Scancode::S)) movePaddle(p1,  1);

            if (mode == GameMode::VS_COMPUTER) {
                updateAIPaddle(p2, ball);
            } else {
                if (sf::Keyboard::isKeyPressed(sf::Keyboard::Scancode::Up))   movePaddle(p2, -1);
                if (sf::Keyboard::isKeyPressed(sf::Keyboard::Scancode::Down)) movePaddle(p2,  1);
            }

            int result = updateBall(ball, ballSpeed);
            if (result == 1) {
                p1.score++; flashTimer = FLASH_FRAMES; ball.reset(ballSpeed);
                if (p1.score >= SCORE_TO_WIN) { state = GameState::GAME_OVER; winner = 1; }
            } else if (result == 2) {
                p2.score++; flashTimer = FLASH_FRAMES; ball.reset(ballSpeed);
                if (p2.score >= SCORE_TO_WIN) { state = GameState::GAME_OVER; winner = 2; }
            }

            checkPaddleCollision(ball, p1, ballSpeed);
            checkPaddleCollision(ball, p2, ballSpeed);
            if (flashTimer > 0) flashTimer--;
        }

        window.clear(BG_COLOR);

        if (state == GameState::WAITING) {
            if (menuBGLoaded) {
                sf::Sprite bg(menuTex);  // Sprite: a drawable image from a texture
                bg.setScale(sf::Vector2f((float)SCREEN_WIDTH  / menuTex.getSize().x,
                                         (float)SCREEN_HEIGHT / menuTex.getSize().y));
                window.draw(bg);
            }
            window.draw(demoBall);

            if (fontLoaded) {
                drawText(window, font, "WELCOME TO SAID's GAME", 20, sf::Color(220, 230, 255), 32.0f);

                // sin() produces a wave 0→1→0 every 120 frames — maps to brightness 190→255→190
                float   pulse = 0.5f + 0.5f * std::sin(animFrame * 3.14159f / 60.0f);
                uint8_t br    = static_cast<uint8_t>(190 + pulse * 65);
                drawText(window, font, "PING PONG", 68, sf::Color(br, br, br), 65.0f);

                drawText(window, font, "Choose your game mode:", 19, sf::Color(230, 230, 255), 175.0f);
                drawModeBox(window, font, "[ 1 ]   VS Computer", 212.0f, previewMode == GameMode::VS_COMPUTER);
                drawModeBox(window, font, "[ 2 ]   VS Player 2", 288.0f, previewMode == GameMode::VS_PLAYER);

                std::string hint = (previewMode == GameMode::VS_COMPUTER)
                    ? "Player 1: W / S                  Computer moves by itself"
                    : "Player 1: W / S                  Player 2: UP / DOWN";
                drawText(window, font, hint, 17, sf::Color(220, 230, 255), 366.0f);

                // animFrame < 88 → text visible 88 frames, hidden 32 frames → blinking effect
                if (animFrame < 88)
                    drawText(window, font, "SPACE  or  ENTER  to Start", 26, sf::Color(255, 230, 80), 415.0f);

                drawText(window, font, "Use  1 / 2   or   UP / DOWN   to switch mode", 15, sf::Color(200, 210, 240), 468.0f);
            }

        } else {
            if (gameBGLoaded) {
                sf::Sprite bg(gameTex);
                bg.setScale(sf::Vector2f((float)SCREEN_WIDTH  / gameTex.getSize().x,
                                         (float)SCREEN_HEIGHT / gameTex.getSize().y));
                window.draw(bg);
            }

            if (flashTimer > 0) {
                // Alpha fades from 150 to 0 as flashTimer counts down to 0
                uint8_t alpha = static_cast<uint8_t>((float)flashTimer / FLASH_FRAMES * 150);
                sf::RectangleShape flash(sf::Vector2f(SCREEN_WIDTH, SCREEN_HEIGHT));
                flash.setFillColor(sf::Color(255, 255, 255, alpha));
                window.draw(flash);
            }

            drawDashedLine(window);
            window.draw(p1.shape);
            window.draw(p2.shape);
            window.draw(ball.shape);
            if (fontLoaded) drawScores(window, font, p1.score, p2.score, mode);

            if (state == GameState::GAME_OVER) {
                sf::RectangleShape overlay(sf::Vector2f(SCREEN_WIDTH, SCREEN_HEIGHT));
                overlay.setFillColor(sf::Color(0, 0, 0, 155));
                window.draw(overlay);

                if (fontLoaded) {
                    // Nested ternary: winner 1 → P1, else check mode for Computer vs Player2
                    std::string msg = (winner == 1) ? "PLAYER 1 WINS!"
                                    : (mode == GameMode::VS_COMPUTER ? "COMPUTER WINS!" : "PLAYER 2 WINS!");
                    drawText(window, font, msg,              64, sf::Color::Yellow,        195.0f);
                    drawText(window, font, "R  -  Play Again", 28, sf::Color::White,       288.0f);
                    drawText(window, font, "M  -  Main Menu",  28, sf::Color(180,180,180), 330.0f);
                }
            }
        }

        window.display();
    }

    return 0;
}