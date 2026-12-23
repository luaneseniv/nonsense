#pragma once
#include "framework/Actor.h"


namespace Nonsense
{

class UWorld;
struct FProjectileData;
struct FProjectileSpawnData;

class AProjectile : public AActor
{
public:
    AProjectile(UWorld* owingWorld, AActor* owner, const FProjectileData& data);

    virtual void Tick(float deltaTime) override;
    void SetProjectileData(const FProjectileSpawnData& data);

protected:
    virtual void BeginPlay() override;
    virtual void OnActorBeginOverlap(AActor* other) override;

private: // functions
    virtual void Launch(float deltaTime);
    
private: // variables
    AActor* mOwner;
    float mSpeed;
    float mDamage;

public: // Getters Setters
    float GetSpeed() const { return mSpeed; }
    float GetDamage() const { return mDamage; }

    void SetSpeed(float newSpeed) { mSpeed = newSpeed; }
    void SetDamage(float newDamage) { mDamage = newDamage; }
};


} // namespace Nonsense