#pragma once
#include <SFML/System/Vector2.hpp>

namespace Nonsense
{

struct FProjectileData
{
    sf::Vector2f location;
    float angle;
    float speed;
    float damage;
};

} // namespace Nonsense
