#include "component/WeaponComponent.h"

#include "projectile/LaserBeam.h"
#include "framework/World.h"

namespace Nonsense
{

UWeaponComponent::UWeaponComponent(AActor *owner)
    : mOwner{owner}
    , mCooldownClock{}
    , mFireRate{0.1f}
    , mWeaponLevel{1}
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
