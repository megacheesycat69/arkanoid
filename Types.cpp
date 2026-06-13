#include "Types.hpp"
#include "Game.hpp"      // полное определение Game нужно для onHit / apply
#include "Constants.hpp"
#include <algorithm>
#include <stdexcept>


sf::Color blockColor(const IBlock& blk) {
    if (dynamic_cast<const IndestructibleBlock*>(&blk)) return {120,120,120};
    if (dynamic_cast<const BonusBlock*>        (&blk)) return {255,200, 50};
    if (dynamic_cast<const SpeedBlock*>        (&blk)) return {255, 80, 80};
    if (const auto* m = dynamic_cast<const MultiHpBlock*>(&blk)) {
        if (m->hp >= 4) return {180,  0,180};
        if (m->hp == 3) return { 80,  0,200};
        if (m->hp == 2) return {  0,100,200};
        return                  {  0,180,180};
    }
    return {50,180,50}; // NormalBlock
}


int NormalBlock::onHit(Game& /*game*/) {
    alive = false;
    return 1;
}

int BonusBlock::onHit(Game& game) {
    alive = false;
    auto pos = shape.getPosition();
    game.spawnFallingBonus(pos.x + BLOCK_W / 2 - 12, pos.y, bonusIndex);
    return 1;
}

int SpeedBlock::onHit(Game& game) {
    alive = false;
    game.globalBallSpeed = std::min(game.globalBallSpeed + 20.f, 600.f);
    return 1;
}

int MultiHpBlock::onHit(Game& /*game*/) {
    --hp;
    shape.setFillColor(blockColor(*this));
    if (hp <= 0) { alive = false; return 1; }
    return 1;
}


void WidePaddleBonus::apply(Game& g) {
    g.paddleW = std::min(g.paddleW + 40.f, 220.f);
    g.paddle.setSize({g.paddleW, 14.f});
    g.paddle.setOrigin({g.paddleW / 2, 7.f});
}

void NarrowPaddleBonus::apply(Game& g) {
    g.paddleW = std::max(g.paddleW - 30.f, 40.f);
    g.paddle.setSize({g.paddleW, 14.f});
    g.paddle.setOrigin({g.paddleW / 2, 7.f});
}

void FastBallBonus::apply(Game& g) {
    g.globalBallSpeed = std::min(g.globalBallSpeed + 60.f, 600.f);
    for (auto& b : g.balls) g.normalizeBall(b);
}

void SlowBallBonus::apply(Game& g) {
    g.globalBallSpeed = std::max(g.globalBallSpeed - 60.f, 140.f);
    for (auto& b : g.balls) g.normalizeBall(b);
}

void StickyBonus::apply(Game& g) {
    for (auto& b : g.balls) b.sticky = true;
}

void ShieldBonus::apply(Game& g) {
    g.bottomShield = true;
}

void ExtraBallBonus::apply(Game& g) {
    g.spawnBall(20.f, 0);
    g.launchBall(g.balls.back());
}

//Фабрика бонусов
std::unique_ptr<IBonus> makeBonusByIndex(int idx) {
    switch (idx) {
        case 0: return std::make_unique<WidePaddleBonus>();
        case 1: return std::make_unique<NarrowPaddleBonus>();
        case 2: return std::make_unique<FastBallBonus>();
        case 3: return std::make_unique<SlowBallBonus>();
        case 4: return std::make_unique<StickyBonus>();
        case 5: return std::make_unique<ShieldBonus>();
        case 6: return std::make_unique<ExtraBallBonus>();
        default: throw std::invalid_argument("Unknown bonus index");
    }
}
