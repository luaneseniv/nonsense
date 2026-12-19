#pragma once
#include <SFML/System/Vector2.hpp>

#include "framework/Core.h"
#include "framework/MathUtility.h"
#include "projectile/Projectile.h"

namespace Nonsense
{

enum class EWeaponType
{
    Laser,
    MiniGun,
    Missle,
    Plasma
};

struct FProjectileSpawnData // only Position and rotation
{
    sf::Vector2f offset;
    float angleOffset;
};

struct FWeaponLevelData
{
    TArray<FProjectileSpawnData> spawnPoints;
    float speed;
    float damage;
};

struct FWeaponData
{
    EWeaponType type;
    float fireRate;
    TArray<FWeaponLevelData> levels;

    const FWeaponLevelData& GetWeaponDataByLevel(int level) const
    {
        if (levels.empty())
        {
            static FWeaponLevelData emptyData{};
            return emptyData;
        }

        int index = Clamp(level, 0, (int)levels.size());

        return levels[index];
    }
};


} // namespace Nonsense
