#include "component/WeaponComponent.h"


namespace Nonsense
{

UWeaponComponent::UWeaponComponent(AActor *owner, EWeaponType weaponType, float fireRate)
    : mOwner{owner}
    , mCooldownClock{}
    , mLevel{1}
    , mMaxLevel{5}
    , mWeaponData{ FWeaponData(weaponType, fireRate) }
{
    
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
    return mCooldownClock.getElapsedTime().asSeconds() < mFireRate;
}

void UWeaponComponent::FireImpl()
{
    mCooldownClock.restart();
}



} // namespace Nonsense
