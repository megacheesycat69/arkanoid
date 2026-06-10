#include "Game.hpp"
#include "Constants.hpp"
#include "Physics.hpp"

#include <cmath>
#include <cstdlib>
#include <ctime>
#include <algorithm>
#include <optional>

// ═══════════════════════════════════════════════════════════════
//  Конструктор
// ═══════════════════════════════════════════════════════════════
Game::Game()
    : win(sf::VideoMode({(unsigned)WIN_W, (unsigned)WIN_H}), "Arkanoid")
{
    win.setFramerateLimit(60);
    srand((unsigned)time(nullptr));

    if (!font.openFromFile("C:/Windows/Fonts/arial.ttf"))
        if (!font.openFromFile("C:/Windows/Fonts/calibri.ttf"))
            font.openFromFile("/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf");

    resetGame();
}

// ═══════════════════════════════════════════════════════════════
//  Инициализация / сброс
// ═══════════════════════════════════════════════════════════════
void Game::resetGame() {
    score = 0;   losses = 0;
    gameOver = false; win_condition = false;
    paddleW = 110.f;
    globalBallSpeed = 280.f;
    bottomShield = false;
    hasTrajectoryBonus = false;
    bonuses.clear();
    movingBlock.reset();
    balls.clear();

    paddle.setSize({paddleW, 14.f});
    paddle.setOrigin({paddleW / 2, 7.f});
    paddle.setPosition({WIN_W / 2.f, PADDLE_Y});
    paddle.setFillColor(sf::Color(100, 200, 255));

    shield.setSize({(float)WIN_W, 8.f});
    shield.setPosition({0, WIN_H - 8.f});
    shield.setFillColor(sf::Color(255, 220, 0, 200));

    spawnBall();
    buildBlocks();
}

void Game::buildBlocks() {
    blocks.clear();
    BonusType bonusPool[] = {
        BO_PADDLE_WIDE, BO_PADDLE_NARROW, BO_BALL_FAST,
        BO_BALL_SLOW,   BO_STICKY,        BO_BOTTOM_SHIELD, BO_EXTRA_BALL
    };

    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) {
            Block blk;
            int roll = rand() % 100;
            if      (roll < 8)  blk.type = BT_INDESTRUCTIBLE;
            else if (roll < 20) blk.type = BT_BONUS;
            else if (roll < 32) blk.type = BT_SPEED;
            else if (roll < 50) blk.type = BT_MULTI_HP;
            else                blk.type = BT_NORMAL;

            blk.hp         = (blk.type == BT_MULTI_HP) ? (rand() % 4 + 2) : 1;
            blk.hasBonus   = (blk.type == BT_BONUS);
            blk.hiddenBonus = bonusPool[rand() % 7];

            float x = BLK_OFF_X + c * (BLOCK_W + 4.f);
            float y = BLK_OFF_Y + r * (BLOCK_H + 4.f);
            blk.shape.setSize({BLOCK_W - 2, BLOCK_H - 2});
            blk.shape.setPosition({x, y});
            blk.shape.setFillColor(blockColor(blk.type, blk.hp));
            blk.alive = true;
            blocks.push_back(blk);
        }
    }
}

// ═══════════════════════════════════════════════════════════════
//  Спавн объектов
// ═══════════════════════════════════════════════════════════════
void Game::spawnBall(float ox, float oy) {
    Ball b;
    b.shape.setRadius(BALL_RADIUS);
    b.shape.setOrigin({BALL_RADIUS, BALL_RADIUS});
    b.shape.setFillColor(sf::Color::White);
    b.shape.setPosition({WIN_W / 2.f + ox, PADDLE_Y - 30.f + oy});
    b.sticky    = true;
    b.stickyOffX = ox;
    b.vel       = {0, 0};
    b.alive     = true;
    balls.push_back(b);
}

void Game::spawnFallingBonus(float x, float y, BonusType bt) {
    FallingBonus fb;
    fb.shape.setSize({24.f, 14.f});
    fb.shape.setPosition({x, y});
    fb.type  = bt;
    fb.alive = true;

    sf::Color col;
    switch (bt) {
        case BO_PADDLE_WIDE:   col = sf::Color(  0, 255, 100); break;
        case BO_PADDLE_NARROW: col = sf::Color(255, 100,   0); break;
        case BO_BALL_FAST:     col = sf::Color(255,  50,  50); break;
        case BO_BALL_SLOW:     col = sf::Color(100, 100, 255); break;
        case BO_STICKY:        col = sf::Color(200, 200,   0); break;
        case BO_BOTTOM_SHIELD: col = sf::Color(255, 255,   0); break;
        case BO_EXTRA_BALL:    col = sf::Color(  0, 255, 255); break;
    }
    fb.shape.setFillColor(col);
    bonuses.push_back(fb);
}

void Game::spawnMovingBlock() {
    movingBlock = std::make_unique<MovingBlock>();
    movingBlock->shape.setSize({BLOCK_W, BLOCK_H});
    movingBlock->shape.setFillColor(sf::Color(255, 140, 0));
    movingBlock->shape.setPosition({WIN_W / 2.f, WIN_H / 2.f});
    movingBlock->vel   = {140.f, 0.f};
    movingBlock->hp    = 3;
    movingBlock->alive = true;
}

// ═══════════════════════════════════════════════════════════════
//  Физика мяча
// ═══════════════════════════════════════════════════════════════
void Game::launchBall(Ball& b) {
    float angle = (float)(rand() % 60 + 60) * 3.14159f / 180.f;
    b.vel = { globalBallSpeed * cosf(angle - 3.14159f / 2), -globalBallSpeed };
    float len = sqrtf(b.vel.x * b.vel.x + b.vel.y * b.vel.y);
    b.vel.x = b.vel.x / len * globalBallSpeed;
    b.vel.y = b.vel.y / len * globalBallSpeed;
    b.sticky = false;
}

void Game::normalizeBall(Ball& b) {
    float len = sqrtf(b.vel.x * b.vel.x + b.vel.y * b.vel.y);
    if (len > 0) {
        b.vel.x = b.vel.x / len * globalBallSpeed;
        b.vel.y = b.vel.y / len * globalBallSpeed;
    }
}

// ═══════════════════════════════════════════════════════════════
//  Применение бонуса
// ═══════════════════════════════════════════════════════════════
void Game::applyBonus(BonusType bt) {
    switch (bt) {
        case BO_PADDLE_WIDE:
            paddleW = std::min(paddleW + 40.f, 220.f);
            paddle.setSize({paddleW, 14.f});
            paddle.setOrigin({paddleW / 2, 7.f});
            break;

        case BO_PADDLE_NARROW:
            paddleW = std::max(paddleW - 30.f, 40.f);
            paddle.setSize({paddleW, 14.f});
            paddle.setOrigin({paddleW / 2, 7.f});
            break;

        case BO_BALL_FAST:
            globalBallSpeed = std::min(globalBallSpeed + 60.f, 600.f);
            for (auto& b : balls) normalizeBall(b);
            break;

        case BO_BALL_SLOW:
            globalBallSpeed = std::max(globalBallSpeed - 60.f, 140.f);
            for (auto& b : balls) normalizeBall(b);
            break;

        case BO_STICKY:
            for (auto& b : balls) b.sticky = true;
            break;

        case BO_BOTTOM_SHIELD:
            bottomShield = true;
            break;

        case BO_EXTRA_BALL:
            spawnBall(20.f, 0);
            launchBall(balls.back());
            break;
    }
}

// ═══════════════════════════════════════════════════════════════
//  Обработка столкновений
// ═══════════════════════════════════════════════════════════════
void Game::handleBallBlockCollision(Ball& ball) {
    for (auto& blk : blocks) {
        if (!blk.alive) continue;
        bool fTop;
        if (!ballHitsRect(ball, blk.shape.getGlobalBounds(), fTop)) continue;

        if (fTop) ball.vel.y = -ball.vel.y;
        else      ball.vel.x = -ball.vel.x;

        if (blk.type == BT_INDESTRUCTIBLE) continue;

        blk.hp--;
        score++;

        if (blk.type == BT_SPEED) {
            globalBallSpeed = std::min(globalBallSpeed + 20.f, 600.f);
            normalizeBall(ball);
        }

        blk.shape.setFillColor(blockColor(blk.type, blk.hp));

        if (blk.hp <= 0) {
            blk.alive = false;
            if (blk.hasBonus) {
                auto pos = blk.shape.getPosition();
                spawnFallingBonus(pos.x + BLOCK_W / 2 - 12, pos.y, blk.hiddenBonus);
            }
        }
        break; // один мяч — один блок за тик
    }
}

void Game::handleBallMovingBlock(Ball& ball) {
    if (!movingBlock || !movingBlock->alive) return;
    bool fTop;
    if (!ballHitsRect(ball, movingBlock->shape.getGlobalBounds(), fTop)) return;

    if (fTop) ball.vel.y = -ball.vel.y;
    else      ball.vel.x = -ball.vel.x;
    movingBlock->hp--;
    score++;
    if (movingBlock->hp <= 0) movingBlock->alive = false;
}

void Game::handleBallBallCollision() {
    for (int i = 0; i < (int)balls.size(); i++) {
        if (!balls[i].alive) continue;
        for (int j = i + 1; j < (int)balls.size(); j++) {
            if (!balls[j].alive) continue;

            auto pi = balls[i].shape.getPosition();
            auto pj = balls[j].shape.getPosition();
            float dx = pj.x - pi.x, dy = pj.y - pi.y;
            float dist = sqrtf(dx * dx + dy * dy);
            if (dist >= BALL_RADIUS * 2 || dist < 0.01f) continue;

            float nx = dx / dist, ny = dy / dist;
            float vi = balls[i].vel.x * nx + balls[i].vel.y * ny;
            float vj = balls[j].vel.x * nx + balls[j].vel.y * ny;

            balls[i].vel.x += (vj - vi) * nx;
            balls[i].vel.y += (vj - vi) * ny;
            balls[j].vel.x += (vi - vj) * nx;
            balls[j].vel.y += (vi - vj) * ny;

            float overlap = BALL_RADIUS * 2 - dist + 0.5f;
            balls[i].shape.move({-nx * overlap / 2, -ny * overlap / 2});
            balls[j].shape.move({ nx * overlap / 2,  ny * overlap / 2});
        }
    }
}

// ═══════════════════════════════════════════════════════════════
//  Обновление (один тик)
// ═══════════════════════════════════════════════════════════════
void Game::update(float dt) {
    if (gameOver || win_condition) return;

    // ── Движение ракетки ───────────────────────────────────────
    float px = paddle.getPosition().x;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left))  px -= 400.f * dt;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right)) px += 400.f * dt;
    px = std::max(paddleW / 2, std::min((float)WIN_W - paddleW / 2, px));
    paddle.setPosition({px, PADDLE_Y});

    // ── Движущийся блок ────────────────────────────────────────
    if (movingBlock && movingBlock->alive) {
        auto& mb = *movingBlock;
        mb.shape.move({mb.vel.x * dt, 0.f});
        auto mbp = mb.shape.getPosition();
        if (mbp.x < 0)              mb.vel.x =  std::abs(mb.vel.x);
        if (mbp.x + BLOCK_W > WIN_W) mb.vel.x = -std::abs(mb.vel.x);

        for (auto& blk : blocks) {
            if (!blk.alive) continue;
            if (rectsIntersect(mb.shape.getGlobalBounds(), blk.shape.getGlobalBounds())) {
                mb.vel.x = -mb.vel.x;
                mb.shape.move({-mb.vel.x * dt * 2, 0.f});
                break;
            }
        }
    }

    // ── Траекторный бонус ──────────────────────────────────────
    if (hasTrajectoryBonus) {
        trajectoryTimer += dt;
        if (trajectoryTimer > 4.f) {
            trajectoryTimer = 0.f;
            for (auto& b : balls) {
                if (!b.sticky && b.alive) {
                    float angle = (float)(rand() % 360) * 3.14159f / 180.f;
                    b.vel.x = cosf(angle) * globalBallSpeed;
                    b.vel.y = sinf(angle) * globalBallSpeed;
                    if (b.vel.y > 0) b.vel.y = -b.vel.y;
                }
            }
        }
    }

    // ── Движение мячей ─────────────────────────────────────────
    for (auto& ball : balls) {
        if (!ball.alive) continue;

        if (ball.sticky) {
            ball.shape.setPosition({px + ball.stickyOffX, PADDLE_Y - 20.f});
            continue;
        }

        ball.shape.move(ball.vel * dt);
        auto bp = ball.shape.getPosition();

        // Стены
        if (bp.x - BALL_RADIUS < 0) {
            ball.shape.setPosition({BALL_RADIUS, bp.y});
            ball.vel.x = -ball.vel.x;
        }
        if (bp.x + BALL_RADIUS > WIN_W) {
            ball.shape.setPosition({WIN_W - BALL_RADIUS, bp.y});
            ball.vel.x = -ball.vel.x;
        }
        if (bp.y - BALL_RADIUS < 0) {
            ball.shape.setPosition({bp.x, BALL_RADIUS});
            ball.vel.y = -ball.vel.y;
        }

        // Щит снизу
        if (bottomShield && bp.y + BALL_RADIUS >= WIN_H - 8.f) {
            ball.shape.setPosition({bp.x, WIN_H - 8.f - BALL_RADIUS});
            ball.vel.y  = -ball.vel.y;
            bottomShield = false;
        }

        // Ракетка
        auto padB = paddle.getGlobalBounds();
        if (bp.y + BALL_RADIUS >= padB.position.y &&
            bp.y - BALL_RADIUS <= padB.position.y + padB.size.y &&
            bp.x > padB.position.x && bp.x < padB.position.x + padB.size.x &&
            ball.vel.y > 0)
        {
            ball.shape.setPosition({bp.x, padB.position.y - BALL_RADIUS});
            float rel   = (bp.x - (padB.position.x + padB.size.x / 2)) / (padB.size.x / 2);
            float angle = rel * 60.f * 3.14159f / 180.f;
            ball.vel.x  =  sinf(angle) * globalBallSpeed;
            ball.vel.y  = -cosf(angle) * globalBallSpeed;
        }

        handleBallBlockCollision(ball);
        handleBallMovingBlock(ball);

        // Мяч упал за нижний край
        if (bp.y - BALL_RADIUS > WIN_H) {
            ball.alive = false;
            int aliveCnt = 0;
            for (auto& bb : balls) if (bb.alive) aliveCnt++;

            if (aliveCnt == 0) {
                score -= 5;
                losses++;
                paddleW = std::max(paddleW - 15.f, 40.f);
                paddle.setSize({paddleW, 14.f});
                paddle.setOrigin({paddleW / 2, 7.f});

                if (losses >= 5) { gameOver = true; return; }

                ball.alive     = true;
                ball.sticky    = true;
                ball.stickyOffX = 0;
                ball.shape.setPosition({px, PADDLE_Y - 20.f});
                ball.vel = {0, 0};
            }
        }
    }

    // Если все мячи мертвы — восстанавливаем один
    int aliveCnt = 0;
    for (auto& b : balls) if (b.alive) aliveCnt++;
    if (aliveCnt == 0) { balls.clear(); spawnBall(); }

    handleBallBallCollision();

    // ── Падающие бонусы ────────────────────────────────────────
    for (auto& fb : bonuses) {
        if (!fb.alive) continue;
        fb.shape.move({0.f, fb.vy * dt});
        if (rectsIntersect(fb.shape.getGlobalBounds(), paddle.getGlobalBounds())) {
            applyBonus(fb.type);
            fb.alive = false;
        }
        if (fb.shape.getPosition().y > WIN_H) fb.alive = false;
    }
    bonuses.erase(
        std::remove_if(bonuses.begin(), bonuses.end(),
                       [](const FallingBonus& fb){ return !fb.alive; }),
        bonuses.end());

    // ── Проверка победы ────────────────────────────────────────
    bool anyDestructible = false;
    for (auto& blk : blocks)
        if (blk.alive && blk.type != BT_INDESTRUCTIBLE) anyDestructible = true;
    if (!anyDestructible) win_condition = true;
}

// ═══════════════════════════════════════════════════════════════
//  Отрисовка
// ═══════════════════════════════════════════════════════════════
void Game::drawText(const std::string& s, float x, float y,
                    unsigned sz, sf::Color col)
{
    sf::Text t(font, s, sz);
    t.setPosition({x, y});
    t.setFillColor(col);
    win.draw(t);
}

void Game::draw() {
    win.clear(sf::Color(20, 20, 35));

    // Блоки
    for (auto& blk : blocks) {
        if (!blk.alive) continue;
        win.draw(blk.shape);
        if (blk.type == BT_MULTI_HP) {
            auto pos = blk.shape.getPosition();
            drawText(std::to_string(blk.hp), pos.x + BLOCK_W / 2 - 5, pos.y + 3, 11);
        }
    }

    // Движущийся блок
    if (movingBlock && movingBlock->alive) {
        win.draw(movingBlock->shape);
        auto p = movingBlock->shape.getPosition();
        drawText("M:" + std::to_string(movingBlock->hp), p.x + 2, p.y + 3, 11, sf::Color::Black);
    }

    // Бонусы, щит, ракетка, мячи
    for (auto& fb : bonuses) if (fb.alive) win.draw(fb.shape);
    if (bottomShield) win.draw(shield);
    win.draw(paddle);
    for (auto& b : balls) if (b.alive) win.draw(b.shape);

    // HUD
    drawText("Score: " + std::to_string(score) +
             "  Losses: " + std::to_string(losses) + "/5" +
             "  Speed: " + std::to_string((int)globalBallSpeed),
             10, 10, 18);

    drawText("Green=Wide  Red=Fast  Blue=Slow\nYellow=Sticky  Gold=Shield  Cyan=+Ball",
             WIN_W - 230, 4, 11, sf::Color(180, 180, 180));

    drawText("Space=Launch  R=Restart  M=MovBlock  T=Trajectory  Esc=Quit",
             10, WIN_H - 22, 12, sf::Color(140, 140, 140));

    // Экран завершения игры
    if (gameOver || win_condition) {
        sf::RectangleShape overlay({(float)WIN_W, (float)WIN_H});
        overlay.setFillColor(sf::Color(0, 0, 0, 160));
        win.draw(overlay);

        std::string msg = win_condition ? "YOU WIN!" : "GAME OVER";
        sf::Color   mc  = win_condition ? sf::Color(80, 255, 80) : sf::Color(255, 80, 80);
        sf::Text t(font, msg, 48);
        t.setFillColor(mc);
        auto lb = t.getLocalBounds();
        t.setPosition({WIN_W / 2.f - lb.size.x / 2, WIN_H / 2.f - 70});
        win.draw(t);

        drawText("Score: " + std::to_string(score) +
                 "\nPress R to restart   Esc to quit",
                 WIN_W / 2.f - 140, WIN_H / 2.f + 10, 22);
    }

    win.display();
}

// ═══════════════════════════════════════════════════════════════
//  Главный игровой цикл
// ═══════════════════════════════════════════════════════════════
void Game::run() {
    sf::Clock clock;
    while (win.isOpen()) {
        while (const std::optional<sf::Event> evt = win.pollEvent()) {
            if (evt->is<sf::Event::Closed>()) win.close();
            if (const auto* kp = evt->getIf<sf::Event::KeyPressed>()) {
                if (kp->code == sf::Keyboard::Key::Escape) win.close();
                if (kp->code == sf::Keyboard::Key::R)     resetGame();
                if (kp->code == sf::Keyboard::Key::Space)
                    for (auto& b : balls) if (b.sticky) launchBall(b);
                if (kp->code == sf::Keyboard::Key::M && !movingBlock)
                    spawnMovingBlock();
                if (kp->code == sf::Keyboard::Key::T) {
                    hasTrajectoryBonus = true;
                    trajectoryTimer = 0;
                }
            }
        }
        float dt = std::min(clock.restart().asSeconds(), 0.05f);
        update(dt);
        draw();
    }
}
