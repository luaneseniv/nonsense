#include "component/WeaponComponent.h"
#include "projectile/ProjectileData.h"
#include "framework/World.h"

// temporary
#include "projectile/LaserBeam.h"

namespace Nonsense
{

UWeaponComponent::UWeaponComponent(AActor *owner, EWeaponType weaponType, float fireRate)
    : mOwner{owner}
    , mCooldownClock{}
    , mCurrentLevel{1}
    , mWeaponData{ FWeaponData(weaponType, fireRate) }
{
    ConstructWeaponData();
    
    assertf(GetOwner(), "Weapon's owner is not valid!");
    assertf(IsValidWeaponData(), "WeaponData is not constructed");
}

void UWeaponComponent::ConstructWeaponData()
{
    // hardcore the values. TODO: build from config file
    TMap<uint8, FWeaponLevelData> weaponLevelDataMap
    {
        {
            1, //level
            FWeaponLevelData(
                TArray<FProjectileSpawnData>{ 
                    FProjectileSpawnData{ {0.0f, -15.0f}, -90.0f } 
                }
                , 200.0f, 10.0f) // speed, damage
        },
        {
            2,
            FWeaponLevelData(
                TArray<FProjectileSpawnData>{ 
                    FProjectileSpawnData{ {-15.0f, -15.0f}, -90.0f },
                    FProjectileSpawnData{ { 15.0f, -15.0f}, -90.0f }
                }
                , 240.0f, 15.0f)
        },
        {
            3,
            FWeaponLevelData(
                TArray<FProjectileSpawnData>{
                    FProjectileSpawnData{ {  0.0f, -15.0f}, -90.0f },
                    FProjectileSpawnData{ {-15.0f, -05.0f}, -95.0f },
                    FProjectileSpawnData{ { 15.0f, -05.0f}, -85.0f }
                }
                , 280.0f, 20.0f)
        },
        {
            4,
            FWeaponLevelData(
                TArray<FProjectileSpawnData>{
                    FProjectileSpawnData{ {-15.0f, -15.0f}, -90.0f },
                    FProjectileSpawnData{ { 15.0f, -15.0f}, -90.0f },
                    FProjectileSpawnData{ {-20.0f, -05.0f}, -120.0f },
                    FProjectileSpawnData{ { 20.0f, -05.0f}, -60.0f }
                }
                , 320.0f, 30.0f)
        },
        {
            5,
            FWeaponLevelData(
                TArray<FProjectileSpawnData>{
                    FProjectileSpawnData{ {-15.0f, -15.0f}, -90.0f },
                    FProjectileSpawnData{ { 15.0f, -15.0f}, -90.0f },
                    FProjectileSpawnData{ {-15.0f, -05.0f}, -100.0f },
                    FProjectileSpawnData{ { 15.0f, -05.0f}, -80.0f },
                    FProjectileSpawnData{ {-20.0f, -00.0f}, -120.0f },
                    FProjectileSpawnData{ { 20.0f, -00.0f}, -60.0f }
                }
                , 360.0f, 40.0f)
        }
    };

    mWeaponData.UpdateWeaponLevelDataMap(MoveTemp(weaponLevelDataMap));
}

void UWeaponComponent::Fire()
{
    if (CanFire() && !IsOnCooldown())
    {
        FireImpl();
    }
}

bool UWeaponComponent::CanFire() const
{
    return true;
}

bool UWeaponComponent::IsOnCooldown() const
{
    return mCooldownClock.getElapsedTime().asSeconds() < mWeaponData.fireRate;
}

void UWeaponComponent::FireImpl()
{
    mCooldownClock.restart();

    FWeaponLevelData currentLevelData = mWeaponData.GetWeaponDataByLevel(GetCurrentWeaponLevel());
    const sf::Vector2f playerPos = GetOwner()->GetActorLocation();
    
    // TODO: get projectile class from weapon type
    for(const auto& spawnPoint : currentLevelData.spawnPoints)
    {
        // Spawn the projectile
        TWeakPtr<AProjectile> projectile = GetOwner()->GetCurrentWorld()->SpawnActor<ALaserBeam>(GetOwner());

        FProjectileData data;
        {
            data.position           = playerPos + spawnPoint.positionOffset;
            data.angle              = spawnPoint.angleOffset;
            data.speed              = currentLevelData.speed;
            data.damage             = currentLevelData.damage;
            data.collisionType      = GetOwner()->GetCollisionType();
            data.collisionProfile   = GetOwner()->GetCollisionProfile();
        }
        projectile.lock()->UpdateProjectileData(data);
        
    }
}

void UWeaponComponent::LevelUp(EWeaponType weaponType)
{
    if (weaponType == EWeaponType::All || weaponType == mWeaponData.weaponType)
    {
        mCurrentLevel = Clamp<uint8>(mCurrentLevel++, 1, mWeaponData.GetMaxWeaponLevel());
    }
}

bool UWeaponComponent::IsValidWeaponData() const
{
    return mWeaponData.GetMaxWeaponLevel() > 0;
}

void UWeaponComponent::Debug_ForceWeaponLevel()
{
    if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Num1))
    {
        mCurrentLevel = 1;
    }
    else if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Num2))
    {
        mCurrentLevel = 2;
    }
    else if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Num3))
    {
        mCurrentLevel = 3;
    }
    else if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Num4))
    {
        mCurrentLevel = 4;
    }
    else if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Num5))
    {
        mCurrentLevel = 5;
    }
}

} // namespace Nonsense
