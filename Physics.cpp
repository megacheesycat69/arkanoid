#include "Physics.hpp"
#include "Constants.hpp"
#include <algorithm>

bool rectsIntersect(const sf::FloatRect& a, const sf::FloatRect& b) {
    return a.position.x < b.position.x + b.size.x &&
           a.position.x + a.size.x > b.position.x &&
           a.position.y < b.position.y + b.size.y &&
           a.position.y + a.size.y > b.position.y;
}

bool ballHitsRect(const Ball& b, const sf::FloatRect& r, bool& fromTop) {
    auto bc = b.shape.getPosition();
    sf::FloatRect bRect({ bc.x - BALL_RADIUS, bc.y - BALL_RADIUS },
                        { BALL_RADIUS * 2,    BALL_RADIUS * 2    });

    if (!rectsIntersect(bRect, r)) return false;

    float ox = std::min(bRect.position.x + bRect.size.x, r.position.x + r.size.x)
             - std::max(bRect.position.x,                 r.position.x);
    float oy = std::min(bRect.position.y + bRect.size.y, r.position.y + r.size.y)
             - std::max(bRect.position.y,                 r.position.y);

    fromTop = (oy <= ox);
    return true;
}
