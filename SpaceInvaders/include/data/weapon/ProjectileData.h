#pragma once
#include <SFML/System/Vector2.hpp>
#include "framework/Core.h"
#include "framework/CollisionTypes.h"

namespace Nonsense
{

struct FProjectileData
{
    FString name;
    FString texturePath;
    FSensorBound sensorBound;
};

struct FProjectileSpawnData
{
    sf::Vector2f location;
    float angle;
    float speed;
    float damage;

    uint64 collisionProfile;

    //Collide FXs
};

} // namespace Nonsense
