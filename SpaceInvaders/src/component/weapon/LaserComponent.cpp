#include "component/weapon/LaserComponent.h"
#include "framework/Core.h"
#include "projectile/LaserBeam.h"
#include "framework/World.h"

namespace Nonsense
{

ULaserComponent::ULaserComponent(AActor *owner, float fireRate)
    : UWeaponComponent{owner},
    mCooldownClock{},
    mFireRate{fireRate}
{

}


void ULaserComponent::FireImpl()
{
    UWeaponComponent::FireImpl();

    // Spawn the projectile
    TWeakPtr<ALaserBeam> laserBeam = GetOwner()->GetCurrentWorld()->SpawnActor<ALaserBeam>(GetOwner());
    laserBeam.lock()->SetActorLocation(GetOwner()->GetActorLocation());
    laserBeam.lock()->SetActorRotation(GetOwner()->GetActorRotation());
}

} // namespace Nonsense