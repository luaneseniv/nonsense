#include "projectile/Projectile.h"
#include "projectile/ProjectileData.h"


namespace Nonsense
{

AProjectile::AProjectile(UWorld* owingWorld, AActor* owner, const FString& texturePath)
    : AActor{owingWorld, texturePath}
    , mOwner{owner}
    , mSpeed{0.0f}
    , mDamage{0.0f}
{

}

void AProjectile::Tick(float deltaTime)
{
    AActor::Tick(deltaTime);

    Launch(deltaTime);

}

void AProjectile::UpdateProjectileData(const FProjectileData &data)
{
    SetActorLocation(data.mPosition);
    SetActorRotation(data.mAngle);
    SetSpeed(data.mSpeed);
    SetDamage(data.mDamage);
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