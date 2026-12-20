#pragma once
#include <SFML/System/Vector2.hpp>

namespace Nonsense
{

struct FProjectileData
{
    sf::Vector2f mPosition;
    float mAngle;
    float mSpeed;
    float mDamage;
};

} // namespace Nonsense
