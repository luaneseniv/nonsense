#pragma once
#include <SFML/System/Vector2.hpp>
#include "framework/Core.h"

namespace Nonsense
{

struct FProjectileData
{
    sf::Vector2f position;
    float angle;
    float speed;
    float damage;
    uint64 collisionType;
    uint64 collisionProfile;
};

} // namespace Nonsense
