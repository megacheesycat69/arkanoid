#pragma once

#include <SFML/Graphics.hpp>
#include <memory>


struct Ball {
    sf::CircleShape shape;
    sf::Vector2f    vel;
    bool  sticky     = false;
    float stickyOffX = 0.f;
    bool  alive      = true;
};


// Контекст, который блок может использовать при ударе
// (определён в Game.hpp — здесь forward-declaration)
class Game;

struct IBlock {
    sf::RectangleShape shape;
    bool alive = true;

    virtual ~IBlock() = default;

    //Возвращает true, если блок может быть уничтожен
    virtual bool isDestructible() const = 0;

    //Вызывается при попадании мяча; возвращает набранные очки
    virtual int  onHit(Game& game) = 0;

    //Текущее кол-во HP (для отображения; 0 = не показывать)
    virtual int  displayHp() const { return 0; }
};

//Обычный блок
struct NormalBlock : IBlock {
    bool isDestructible() const override { return true; }
    int  onHit(Game& game) override;
};

struct IndestructibleBlock : IBlock {
    bool isDestructible() const override { return false; }
    int  onHit(Game& /*game*/) override { return 0; }
};

// Блок с бонусом (1 HP, при смерти роняет капсулу
struct BonusBlock : IBlock {
    int bonusIndex = 0; // индекс типа бонуса (см. IBonus-фабрику)
    bool isDestructible() const override { return true; }
    int  onHit(Game& game) override;
};

//Блок ускорения (1 HP, при ударе ускоряет мяч)
struct SpeedBlock : IBlock {
    bool isDestructible() const override { return true; }
    int  onHit(Game& game) override;
};

//Многоударный блок 
struct MultiHpBlock : IBlock {
    int hp = 2;
    bool isDestructible() const override { return true; }
    int  onHit(Game& game) override;
    int  displayHp() const override { return hp; }
};

struct IBonus {
    sf::RectangleShape shape;
    float vy   = 160.f;
    bool  alive = true;

    virtual ~IBonus() = default;

    // Применить эффект бонуса к игре
    virtual void apply(Game& game) = 0;

    // Цвет капсулы
    virtual sf::Color capsuleColor() const = 0;
};

struct WidePaddleBonus   : IBonus { void apply(Game& g) override; sf::Color capsuleColor() const override { return {  0,255,100}; } };
struct NarrowPaddleBonus : IBonus { void apply(Game& g) override; sf::Color capsuleColor() const override { return {255,100,  0}; } };
struct FastBallBonus     : IBonus { void apply(Game& g) override; sf::Color capsuleColor() const override { return {255, 50, 50}; } };
struct SlowBallBonus     : IBonus { void apply(Game& g) override; sf::Color capsuleColor() const override { return {100,100,255}; } };
struct StickyBonus       : IBonus { void apply(Game& g) override; sf::Color capsuleColor() const override { return {200,200,  0}; } };
struct ShieldBonus       : IBonus { void apply(Game& g) override; sf::Color capsuleColor() const override { return {255,255,  0}; } };
struct ExtraBallBonus    : IBonus { void apply(Game& g) override; sf::Color capsuleColor() const override { return {  0,255,255}; } };


struct MovingBlock {
    sf::RectangleShape shape;
    sf::Vector2f       vel;
    int  hp    = 3;
    bool alive = true;
};

//Фабрики
// Создать случайный бонус-объект (0..6)
std::unique_ptr<IBonus> makeBonusByIndex(int idx);

//Цвет блока по его динамическому типу
sf::Color blockColor(const IBlock& blk);
