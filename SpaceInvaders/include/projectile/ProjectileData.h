#pragma once
#include <SFML/System/Vector2.hpp>

namespace Nonsense
{

struct FProjectileData
{
    sf::Vector2f position;
    float angle;
    float speed;
    float damage;
};

} // namespace Nonsense
