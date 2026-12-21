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
    Plasma,

    All
};

struct FProjectileSpawnData // only Position and rotation
{
    FProjectileSpawnData()
        : positionOffset{0.0f, 0.0f}
        , angleOffset{0.0f}
    {}

    FProjectileSpawnData(sf::Vector2f inPositionOffset, float inAngleOffset)
        : positionOffset{inPositionOffset}
        , angleOffset{inAngleOffset}
    {}

    sf::Vector2f positionOffset;
    float angleOffset;
};

struct FWeaponLevelData
{
    FWeaponLevelData(TArray<FProjectileSpawnData> inSpawnPoints, float inSpeed, float inDamage)
        : spawnPoints{inSpawnPoints}
        , speed{inSpeed}
        , damage{inDamage}
    {}

    TArray<FProjectileSpawnData> spawnPoints;
    float speed;
    float damage;
};

struct FWeaponData
{
public:
    FWeaponData(EWeaponType inWeaponType, float inFireRate)
        : weaponType{inWeaponType}
        , fireRate{inFireRate}
        , maxLevel{0}
    {}
    
    void UpdateWeaponLevelDataMap(TMap<unsigned int, FWeaponLevelData>&& inWeaponLevelDataMap)
    {
        assertf(inWeaponLevelDataMap.size() > 0, "Input weaponLevelDataMap is empty!");
        weaponLevelDataMap = inWeaponLevelDataMap;
        maxLevel = weaponLevelDataMap.size();
    }
    
    unsigned int GetMaxWeaponLevel() const
    {
        return maxLevel;
    }
    
    const FWeaponLevelData& GetWeaponDataByLevel(unsigned int inLevel) const
    {
        // already guaranteed at WeaponComponent::IsValidWeaponData()
        return weaponLevelDataMap.at(inLevel);
    }

public:
    EWeaponType weaponType;
    float fireRate; //per second
    
private:
    unsigned int maxLevel;
    TMap<unsigned int, FWeaponLevelData> weaponLevelDataMap;
};


} // namespace Nonsense
