#include "projectile/Projectile.h"
#include "data/weapon/ProjectileData.h"


namespace Nonsense
{

AProjectile::AProjectile(UWorld* owingWorld, AActor* owner, const FProjectileData& data)
    : AActor{owingWorld, data.texturePath}
    , mOwner{owner}
    , mSpeed{0.0f}
    , mDamage{0.0f}
{
    SetActorName(data.name);
    SetActorSensorBound(data.sensorBound);
    SetCollisionChannel(ECollisionChannel::PROJECTILE);
}

void AProjectile::Tick(float deltaTime)
{
    AActor::Tick(deltaTime);

    Launch(deltaTime);
}

void AProjectile::SetProjectileData(const FProjectileSpawnData &data)
{
    SetActorLocation(data.location);
    SetActorRotation(data.angle);
    SetSpeed(data.speed);
    SetDamage(data.damage);

    SetCollisionProfile(data.collisionProfile ^ ECollisionChannel::NEUTRAL); // remove NEUTRAL from the incomming profile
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

void AProjectile::OnActorBeginOverlap(AActor* other)
{
    Destroy();
}

} // namespace Nonsense