#pragma once

#include <SFML/Graphics.hpp>
#include <vector>
#include <memory>
#include <string>
#include "Types.hpp"

class Game {
public:
    Game();
    void run();

private:
    // ── Окно и шрифт ───────────────────────────────────────────
    sf::RenderWindow win;
    sf::Font         font;

    // ── Ракетка ────────────────────────────────────────────────
    sf::RectangleShape paddle;
    float paddleW = 110.f;

    // ── Игровые объекты ────────────────────────────────────────
    std::vector<Ball>         balls;
    std::vector<Block>        blocks;
    std::vector<FallingBonus> bonuses;
    std::unique_ptr<MovingBlock> movingBlock;

    // ── Щит снизу (бонус 6) ────────────────────────────────────
    bool               bottomShield = false;
    sf::RectangleShape shield;

    // ── Состояние игры ─────────────────────────────────────────
    int   score          = 0;
    int   losses         = 0;
    bool  gameOver       = false;
    bool  win_condition  = false;
    float globalBallSpeed = 280.f;

    // ── Траекторный бонус ──────────────────────────────────────
    float trajectoryTimer    = 0.f;
    bool  hasTrajectoryBonus = false;

    // ── Инициализация / сброс ──────────────────────────────────
    void resetGame();
    void buildBlocks();

    // ── Спавн объектов ─────────────────────────────────────────
    void spawnBall(float ox = 0.f, float oy = 0.f);
    void spawnFallingBonus(float x, float y, BonusType bt);
    void spawnMovingBlock();

    // ── Физика и логика ────────────────────────────────────────
    void launchBall(Ball& b);
    void normalizeBall(Ball& b);
    void applyBonus(BonusType bt);

    void handleBallBlockCollision(Ball& ball);
    void handleBallMovingBlock(Ball& ball);
    void handleBallBallCollision();

    // ── Главный цикл ───────────────────────────────────────────
    void update(float dt);
    void draw();
    void drawText(const std::string& s, float x, float y,
                  unsigned sz, sf::Color col = sf::Color::White);
};
