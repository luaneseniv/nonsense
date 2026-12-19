#include "projectile/Projectile.h"
#include "projectile/ProjectileData.h"


namespace Nonsense
{

AProjectile::AProjectile(UWorld* owingWorld, AActor* owner, const FString& texturePath, float speed, float damage)
    : AActor{owingWorld, texturePath},
    mOwner{owner},
    mSpeed{speed},
    mDamage{damage}
{

}

void AProjectile::Tick(float deltaTime)
{
    AActor::Tick(deltaTime);

    Launch(deltaTime);

}

void AProjectile::UpdateProjectileData(const FProjectileData &data)
{
    SetActorLocation(data.location);
    SetActorRotation(data.angle);
    SetSpeed(data.speed);
    SetDamage(data.damage);
}

void AProjectile::BeginPlay()
{
    AActor::BeginPlay();
    SetEnablePhysics(true, true);
}

void AProjectile::Launch(float deltaTime)
{
    AddActorLocationOffset(GetActorForwardVector() * mSpeed * deltaTime);
}

} // namespace Nonsense