#pragma once

#include <SFML/Graphics.hpp>
#include "Types.hpp"

// Пересекаются ли два прямоугольника?
bool rectsIntersect(const sf::FloatRect& a, const sf::FloatRect& b);

// Столкнулся ли мяч с прямоугольником?
// fromTop = true  -> отражать по Y (удар сверху/снизу)
// fromTop = false -> отражать по X (удар сбоку)
bool ballHitsRect(const Ball& b, const sf::FloatRect& r, bool& fromTop);
