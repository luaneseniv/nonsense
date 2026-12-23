#include "data/weapon/WeaponData.h"
#include <functional>

namespace Nonsense
{

TSharedPtr<const FWeaponData> GetWeaponDataFromType(EWeaponType weaponType)
{
    static TMap<const EWeaponType, TSharedPtr<const FWeaponData>> weaponDataMap
    {
        {EWeaponType::Laser,   MakeSharedPtr<const FLaserData>() },
        {EWeaponType::MiniGun, MakeSharedPtr<const FMiniGunData>() },
        {EWeaponType::Missile, MakeSharedPtr<const FMissileData>() },
        {EWeaponType::Plasma,  MakeSharedPtr<const FPlasmaData>() },
    };

    auto it = weaponDataMap.find(weaponType);
    return it == weaponDataMap.end() ? nullptr : it->second;
}

void FWeaponData::UpdateWeaponLevelDataMap(TMap<uint8, FWeaponLevelData>&& inWeaponLevelDataMap)
{
    ASSERT_IF(inWeaponLevelDataMap.size(), "Input mWeaponLevelDataMap is empty!");
    mWeaponLevelDataMap = inWeaponLevelDataMap;
    mMaxLevel = mWeaponLevelDataMap.size();
}

FLaserData::FLaserData()
    : FWeaponData(EWeaponType::Laser)
{
    mMaxLevel                    = 5;
    mFireRate                    = 0.25f;
    mProjectileData.name         = "Projectile_Laser";
    mProjectileData.texturePath  = "SpaceShips/T_Projectile_Laser.png";
    mProjectileData.sensorBound  = FSensorBound{sf::Vector2f{}, 6.0f};

    TMap<uint8, FWeaponLevelData> laserLevelDataMap
    {
        {
            1, //level
            FWeaponLevelData(
                TArray<FProjectileSpawnTransform>{ // position offset, angle offset
                    FProjectileSpawnTransform{ {0.0f, -45.0f}, 0.0f } }
                , 500.0f // speed
                , 10.0f) // damage
        },
        {
            2,
            FWeaponLevelData(
                TArray<FProjectileSpawnTransform>{ 
                    FProjectileSpawnTransform{ {-15.0f, -45.0f}, 0.0f },
                    FProjectileSpawnTransform{ { 15.0f, -45.0f}, 0.0f } }
                , 530.0f
                , 15.0f)
        },
        {
            3,
            FWeaponLevelData(
                TArray<FProjectileSpawnTransform>{
                    FProjectileSpawnTransform{ {  0.0f, -45.0f},  0.0f },
                    FProjectileSpawnTransform{ {-15.0f, -15.0f}, -5.0f },
                    FProjectileSpawnTransform{ { 15.0f, -15.0f}, +5.0f } }
                , 560.0f
                , 20.0f)
        },
        {
            4,
            FWeaponLevelData(
                TArray<FProjectileSpawnTransform>{
                    FProjectileSpawnTransform{ {-15.0f, -45.0f},   0.0f },
                    FProjectileSpawnTransform{ { 15.0f, -45.0f},   0.0f },
                    FProjectileSpawnTransform{ {-20.0f, -15.0f}, -30.0f },
                    FProjectileSpawnTransform{ { 20.0f, -15.0f}, +30.0f } }
                , 560.0f
                , 30.0f)
        },
        {
            5,
            FWeaponLevelData(
                TArray<FProjectileSpawnTransform>{
                    FProjectileSpawnTransform{ {-15.0f, -45.0f},   0.0f },
                    FProjectileSpawnTransform{ { 15.0f, -45.0f},   0.0f },
                    FProjectileSpawnTransform{ {-15.0f, -15.0f}, -10.0f },
                    FProjectileSpawnTransform{ { 15.0f, -15.0f}, +10.0f },
                    FProjectileSpawnTransform{ {-20.0f, -05.0f}, -30.0f },
                    FProjectileSpawnTransform{ { 20.0f, -05.0f}, +30.0f } }
                , 560.0f
                , 40.0f)
        }
    };

    UpdateWeaponLevelDataMap(MoveTemp(laserLevelDataMap));
}

FMiniGunData::FMiniGunData()
    : FWeaponData(EWeaponType::MiniGun)
{
    mMaxLevel                    = 1;
    mFireRate                    = 0.1f;
    mProjectileData.name         = "Projectile_MiniGun";
    mProjectileData.texturePath  = "SpaceShips/T_Projectile_MiniGun.png";
    mProjectileData.sensorBound  = FSensorBound{sf::Vector2f{}, 6.0f};

    TMap<uint8, FWeaponLevelData> miniGunLevelDataMap
    {
        {
            1, //level
            FWeaponLevelData(
                TArray<FProjectileSpawnTransform>{ 
                    FProjectileSpawnTransform{ {0.0f, -45.0f}, 0.0f } }
                , 480.0f //speed
                , 3.0f) // damage
        }
    };

    UpdateWeaponLevelDataMap(MoveTemp(miniGunLevelDataMap));
}

FMissileData::FMissileData()
    : FWeaponData(EWeaponType::Missile)
{
    mMaxLevel                    = 1;
    mFireRate                    = 0.45f;
    mProjectileData.name         = "Projectile_Missile";
    mProjectileData.texturePath  = "SpaceShips/T_Projectile_Missile.png";
    mProjectileData.sensorBound  = FSensorBound{sf::Vector2f{}, 6.0f};

    TMap<uint8, FWeaponLevelData> missileLevelDataMap
    {
        {
            1, //level
            FWeaponLevelData(
                TArray<FProjectileSpawnTransform>{ 
                    FProjectileSpawnTransform{ {0.0f, -45.0f}, 0.0f } }
                , 400.0f //speed
                , 60.0f) // damage
        }
    };

    UpdateWeaponLevelDataMap(MoveTemp(missileLevelDataMap));
}

FPlasmaData::FPlasmaData()
    : FWeaponData(EWeaponType::Plasma)
{
    mMaxLevel                    = 1;
    mFireRate                    = 0.6f;
    mProjectileData.name         = "Projectile_Plasma";
    mProjectileData.texturePath  = "SpaceShips/T_Projectile_Plasma.png";
    mProjectileData.sensorBound  = FSensorBound{sf::Vector2f{}, 6.0f};

    TMap<uint8, FWeaponLevelData> plasmaLevelDataMap
    {
        {
            1, //level
            FWeaponLevelData(
                TArray<FProjectileSpawnTransform>{ 
                    FProjectileSpawnTransform{ {0.0f, -45.0f}, 0.0f } }
                , 480.0f //speed
                , 50.0f) // damage
        }
    };

    UpdateWeaponLevelDataMap(MoveTemp(plasmaLevelDataMap));
}


} // namespace Nonsense


