#pragma once

#include "framework/Core.h"
#include "framework/MathUtility.h"
#include "data/weapon/ProjectileData.h"

namespace Nonsense
{

enum class EWeaponType : uint8
{
    None,
    Laser,
    MiniGun,
    Missile,
    Plasma,
    All
};

struct FProjectileSpawnTransform // only Position and rotation
{
    FProjectileSpawnTransform()
        : positionOffset{0.0f, 0.0f}
        , angleOffset{0.0f}
    {}

    FProjectileSpawnTransform(sf::Vector2f inPositionOffset, float inAngleOffset)
        : positionOffset{inPositionOffset}
        , angleOffset{inAngleOffset}
    {}

    float angleOffset;
    sf::Vector2f positionOffset;
};

struct FWeaponLevelData
{
    FWeaponLevelData(TArray<FProjectileSpawnTransform> inSpawnPoints, float inSpeed, float inDamage)
        : spawnPoints{inSpawnPoints}
        , speed{inSpeed}
        , damage{inDamage}
    {}

    float speed;
    float damage;
    TArray<FProjectileSpawnTransform> spawnPoints;
};

struct FWeaponData
{
public:
    FWeaponData(EWeaponType inWeaponType)
        : mWeaponType{inWeaponType}
        , mMaxLevel{0}
        , mFireRate{0.0f}
        , mProjectileData{}
        , mWeaponLevelDataMap{}
    {}

    virtual ~FWeaponData() = default;

    uint8 GetMaxWeaponLevel() const { return mMaxLevel; }
    EWeaponType GetWeaponType() const { return mWeaponType; }
    float GetFireRate() const { return mFireRate; }
    const FProjectileData& GetProjectileData() const { return mProjectileData; }

    const FWeaponLevelData& GetWeaponLevelData(uint8 inLevel) const { return mWeaponLevelDataMap.at(inLevel); }

protected:
    void UpdateWeaponLevelDataMap(TMap<uint8, FWeaponLevelData>&& inWeaponLevelDataMap);

protected:
    uint8 mMaxLevel;
    EWeaponType mWeaponType;
    float mFireRate; //per second
    FProjectileData mProjectileData;
    TMap<uint8, FWeaponLevelData> mWeaponLevelDataMap;
};

struct FLaserData : public FWeaponData
{
    FLaserData();
};

struct FMiniGunData : public FWeaponData
{
    FMiniGunData();
};

struct FMissileData : public FWeaponData
{
    FMissileData();
};

struct FPlasmaData : public FWeaponData
{
    FPlasmaData();
};

TSharedPtr<const FWeaponData> GetWeaponDataFromType(EWeaponType mWeaponType);

} // namespace Nonsense
