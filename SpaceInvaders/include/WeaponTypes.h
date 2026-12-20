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
        : mPositionOffset{0.0f, 0.0f}
        , mAngleOffset{0.0f}
    {}

    FProjectileSpawnData(sf::Vector2f positionOffset, float angleOffset)
        : mPositionOffset{positionOffset}
        , mAngleOffset{angleOffset}
    {}

    sf::Vector2f mPositionOffset;
    float mAngleOffset;
};

struct FWeaponLevelData
{
    FWeaponLevelData(TArray<FProjectileSpawnData> spawnPoints, float speed, float damage)
        : mSpawnPoints{spawnPoints}
        , mSpeed{speed}
        , mDamage{damage}
    {}

    TArray<FProjectileSpawnData> mSpawnPoints;
    float mSpeed;
    float mDamage;
};

struct FWeaponData
{
public:
    FWeaponData(EWeaponType weaponType, float fireRate)
        : mWeaponType{weaponType}
        , mFireRate{fireRate}
        , mMaxLevel{0}
    {}
    
    void UpdateWeaponLevelDataMap(TMap<unsigned int, FWeaponLevelData>&& weaponLevelDataMap)
    {
        assertf(weaponLevelDataMap.size() > 0, "Input weaponLevelDataMap is empty!");
        mWeaponLevelDataMap = weaponLevelDataMap;
        mMaxLevel = weaponLevelDataMap.size();
    }
    
    unsigned int GetMaxWeaponLevel() const
    {
        return mMaxLevel;
    }
    
    const FWeaponLevelData& GetWeaponDataByLevel(unsigned int level) const
    {
        // already guaranteed at WeaponComponent::IsValidWeaponData()
        return mWeaponLevelDataMap.at(level);
    }

public:
    EWeaponType mWeaponType;
    float mFireRate; //per second
    
private:
    unsigned int mMaxLevel;
    TMap<unsigned int, FWeaponLevelData> mWeaponLevelDataMap;
};


} // namespace Nonsense
