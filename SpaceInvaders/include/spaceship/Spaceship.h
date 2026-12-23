#pragma once
#include "framework/Actor.h"
#include "data/weapon/WeaponData.h"

namespace Nonsense
{

class UWeaponComponent;

class ASpaceship : public AActor
{
public:
    ASpaceship (UWorld* owningWorld, const FString& texturePath = "");
    virtual ~ASpaceship();

    virtual void Tick(float deltaTime) override;
    
    virtual void Attack();

protected:
    virtual void BeginPlay() override;
    
private:
    sf::Vector2f mVelocity;
    // Struct Sockets??? limit to 5 socket points?
    float mSpeed;
    TUniquePtr<UWeaponComponent> mWeaponComponent;

public: // getters setters
    sf::Vector2f GetVelocity() const { return mVelocity; }
    float GetSpeed() const { return mSpeed; }
    UWeaponComponent& GetWeaponComponent();
    const UWeaponComponent& GetWeaponComponent() const;
    
    void SetVelocity(const sf::Vector2f& newVelocity);
    void SetSpeed(float newSpeed);
    void EquipWeapon(EWeaponType weaponType);


};


} // namespace Nonsense