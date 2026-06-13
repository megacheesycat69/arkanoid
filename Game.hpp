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

    //Поля, доступные из Types.cpp
    std::vector<Ball>                      balls;
    std::vector<std::unique_ptr<IBonus>>   bonuses;
    sf::RectangleShape                     paddle;
    float paddleW        = 110.f;
    float globalBallSpeed = 280.f;
    bool  bottomShield   = false;

    void spawnBall(float ox = 0.f, float oy = 0.f);
    void spawnFallingBonus(float x, float y, int bonusIndex);
    void launchBall(Ball& b);
    void normalizeBall(Ball& b);

private:
    //Окно и шрифт
    sf::RenderWindow win;
    sf::Font         font;

    //Игровые объекты
    std::vector<std::unique_ptr<IBlock>>  blocks;
    std::unique_ptr<MovingBlock>          movingBlock;

    //Щит снизу
    sf::RectangleShape shield;

    //Состояние игры
    int  score         = 0;
    int  losses        = 0;
    bool gameOver      = false;
    bool win_condition = false;

    //Траекторный бонус
    float trajectoryTimer    = 0.f;
    bool  hasTrajectoryBonus = false;

    void resetGame();
    void buildBlocks();
    void spawnMovingBlock();

    void handleBallBlockCollision(Ball& ball);
    void handleBallMovingBlock(Ball& ball);
    void handleBallBallCollision();

    void update(float dt);
    void draw();
    void drawText(const std::string& s, float x, float y,
                  unsigned sz, sf::Color col = sf::Color::White);
};
