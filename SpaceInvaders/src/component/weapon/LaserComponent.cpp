#include "component/weapon/LaserComponent.h"
#include "framework/Core.h"
#include "projectile/LaserBeam.h"
#include "framework/World.h"
#include "projectile/ProjectileData.h"

namespace Nonsense
{

ULaserComponent::ULaserComponent(AActor *owner, EWeaponType weaponType, float fireRate)
    : UWeaponComponent{owner, weaponType, fireRate}
{
    ConstructWeaponData();

}

void ULaserComponent::FireImpl()
{
    UWeaponComponent::FireImpl();

    // Spawn the projectile
    // FWeaponLevelData currentLevelData = mWeaponData.GetWeaponDataByLevel(GetWeaponLevel());
    FWeaponLevelData currentLevelData = mWeaponData.GetWeaponDataByLevel(weaponLevel);

    const sf::Vector2f  PlayerPos   = GetOwner()->GetActorLocation();

    // TODO: get projectile class from weapon type
    for(const auto& spawnPoint : currentLevelData.mSpawnPoints)
    {
        TWeakPtr<ALaserBeam> laserBeam = GetOwner()->GetCurrentWorld()->SpawnActor<ALaserBeam>(GetOwner());

        FProjectileData data;
        {
            data.mPosition  = PlayerPos + spawnPoint.mPositionOffset;
            data.mAngle     = spawnPoint.mAngleOffset;
            data.mSpeed     = currentLevelData.mSpeed;
            data.mDamage    = currentLevelData.mDamage;
        }
        laserBeam.lock()->UpdateProjectileData(data);
    }
}


void ULaserComponent::ConstructWeaponData()
{
    assertf(GetOwner(), "Weapon's owner is not valid!");
    
    // hardcore the values. TODO: build from config file
    TMap<unsigned int, FWeaponLevelData> weaponLevelDataMap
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
                    FProjectileSpawnData{ {-20.0f, -05.0f}, -115.0f },
                    FProjectileSpawnData{ { 20.0f, -05.0f}, -65.0f }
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
                    FProjectileSpawnData{ {-20.0f, -00.0f}, -115.0f },
                    FProjectileSpawnData{ { 20.0f, -00.0f}, -65.0f }
                }
                , 360.0f, 40.0f)
        }
    };

    mWeaponData.UpdateWeaponLevelDataMap(MoveTemp(weaponLevelDataMap));
}


void ULaserComponent::Debug_ForceWeaponLevel()
{
    if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Num1))
    {
        weaponLevel = 1;
    }
    else if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Num2))
    {
        weaponLevel = 2;
    }
    else if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Num3))
    {
        weaponLevel = 3;
    }
    else if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Num4))
    {
        weaponLevel = 4;
    }
    else if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Num5))
    {
        weaponLevel = 5;
    }
}

} // namespace Nonsense