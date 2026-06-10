#include "Types.hpp"

sf::Color blockColor(BlockType t, int hp) {
    if (t == BT_INDESTRUCTIBLE) return sf::Color(120, 120, 120);
    if (t == BT_BONUS)          return sf::Color(255, 200,  50);
    if (t == BT_SPEED)          return sf::Color(255,  80,  80);
    if (t == BT_MULTI_HP) {
        if (hp >= 4) return sf::Color(180,   0, 180);
        if (hp == 3) return sf::Color( 80,   0, 200);
        if (hp == 2) return sf::Color(  0, 100, 200);
        return             sf::Color(  0, 180, 180);
    }
    return sf::Color(50, 180, 50);
}
