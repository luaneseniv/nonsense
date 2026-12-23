#include "component/WeaponComponent.h"
#include "data/weapon/ProjectileData.h"
#include "framework/Actor.h"
#include "framework/World.h"
#include "projectile/Projectile.h"


namespace Nonsense
{

UWeaponComponent::UWeaponComponent(AActor *owner, EWeaponType weaponType)
    : mOwner{owner}
    , mCooldownClock{}
    , mCurrentLevel{1}
    , mWeaponData{ GetWeaponDataFromType(weaponType) }
{
    ASSERT_IF(GetOwner(), "Weapon's owner is not valid!");
    ASSERT_IF(mWeaponData, "Weapon data is not initialized!");
    ASSERT_IF(IsValidWeaponData(), "WeaponData is not constructed in %s!", GetOwner()->GetActorName().c_str());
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
    return mCooldownClock.getElapsedTime().asSeconds() < mWeaponData->GetFireRate();
}

void UWeaponComponent::FireImpl()
{
    mCooldownClock.restart();

    const FWeaponLevelData currentLevelData = mWeaponData->GetWeaponLevelData(GetCurrentWeaponLevel());
    const FProjectileData projectileData = mWeaponData->GetProjectileData();
    NS_LOG("Firing Weapon Type: %d - Level = %d", static_cast<int>(mWeaponData->GetWeaponType()), mCurrentLevel);
    
    for(const auto& spawnPoint : currentLevelData.spawnPoints)
    {
        // Spawn the projectile
        TWeakPtr<AProjectile> projectile = GetOwner()->GetCurrentWorld()->SpawnActor<AProjectile>(GetOwner(), projectileData);

        FProjectileSpawnData data;
        {
            data.location           = GetOwner()->GetActorLocation() + spawnPoint.positionOffset;
            data.angle              = GetOwner()->GetActorRotation() + spawnPoint.angleOffset;
            data.speed              = currentLevelData.speed;
            data.damage             = currentLevelData.damage;

            data.collisionProfile   = GetOwner()->GetCollisionProfile();
        }
        projectile.lock()->SetProjectileData(data);
    }
}

void UWeaponComponent::LevelUp(EWeaponType weaponType)
{
    if (weaponType == EWeaponType::All || weaponType == mWeaponData->GetWeaponType())
    {
        mCurrentLevel = Clamp<uint8>(mCurrentLevel + 1, 1, mWeaponData->GetMaxWeaponLevel());
        NS_LOG("Weapon Type: %d - Level = %d", static_cast<int>(weaponType), mCurrentLevel);
    }
    else
    {
        SwitchWeaponType(weaponType);
    }
}

void UWeaponComponent::SwitchWeaponType(EWeaponType newWeaponType)
{
    if (auto newWeaponData = GetWeaponDataFromType(newWeaponType))
    {
        mWeaponData = newWeaponData;
        mCurrentLevel = 1; // reset the weapon's level
    }
    else
    {
        ASSERT_IF(false, "Invalid weapon data type %d", static_cast<int>(newWeaponType));
    }
}

bool UWeaponComponent::IsValidWeaponData() const
{
    return mWeaponData->GetMaxWeaponLevel() > 0;
}

void UWeaponComponent::Debug_ForceWeaponLevel()
{
    if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Num1))
    {
        LevelUp(EWeaponType::Laser);
        sf::sleep(sf::milliseconds(100.0f));
    }
    else if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Num2))
    {
        LevelUp(EWeaponType::MiniGun);
        sf::sleep(sf::milliseconds(100.0f));
    }
    else if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Num3))
    {
        LevelUp(EWeaponType::Missile);
        sf::sleep(sf::milliseconds(100.0f));
    }
    else if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Num4))
    {
        LevelUp(EWeaponType::Plasma);
        sf::sleep(sf::milliseconds(100.0f));
    }
    
}

} // namespace Nonsense
