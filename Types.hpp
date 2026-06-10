#pragma once

#include <SFML/Graphics.hpp>

// ───── Перечисления ─────────────────────────────────────────────
enum BlockType { BT_NORMAL, BT_INDESTRUCTIBLE, BT_BONUS, BT_SPEED, BT_MULTI_HP };
enum BonusType { BO_PADDLE_WIDE, BO_PADDLE_NARROW, BO_BALL_FAST, BO_BALL_SLOW,
                 BO_STICKY, BO_BOTTOM_SHIELD, BO_EXTRA_BALL };

// ───── Структуры ────────────────────────────────────────────────
struct Block {
    sf::RectangleShape shape;
    BlockType type   = BT_NORMAL;
    int       hp     = 1;
    bool      alive  = true;
    BonusType hiddenBonus = BO_PADDLE_WIDE;
    bool      hasBonus    = false;
};

struct FallingBonus {
    sf::RectangleShape shape;
    BonusType type;
    float vy   = 160.f;
    bool  alive = true;
};

struct Ball {
    sf::CircleShape shape;
    sf::Vector2f    vel;
    bool  sticky     = false;
    float stickyOffX = 0.f;
    bool  alive      = true;
};

struct MovingBlock {
    sf::RectangleShape shape;
    sf::Vector2f       vel;
    int  hp    = 3;
    bool alive = true;
};

// ───── Вспомогательная функция цвета блока ──────────────────────
sf::Color blockColor(BlockType t, int hp);
