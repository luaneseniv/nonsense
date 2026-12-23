#include "spaceship/Spaceship.h"
#include "component/WeaponComponent.h"

namespace Nonsense
{

ASpaceship::ASpaceship(UWorld *owningWorld, const FString& texturePath)
    : AActor{owningWorld, texturePath}
    , mVelocity{}
    , mSpeed{300.0f}
{
    SetActorRotation(-90.0f);
}

ASpaceship::~ASpaceship()
{
    
}

void ASpaceship::Tick(float deltaTime)
{
    AActor::Tick(deltaTime);

    AddActorLocationOffset(GetVelocity() * deltaTime);
}

void ASpaceship::BeginPlay()
{
    AActor::BeginPlay();
    SetEnablePhysics(true);
}

void ASpaceship::SetVelocity(const sf::Vector2f& newVelocity)
{
    mVelocity = newVelocity;
}

void ASpaceship::SetSpeed(float newSpeed)
{
    mSpeed = newSpeed;
}

void ASpaceship::EquipWeapon(EWeaponType weaponType)
{
    if (!mWeaponComponent)
    {
        mWeaponComponent = MakeUniquePtr<UWeaponComponent>(this, weaponType);
    }
    else
    {
        mWeaponComponent->SwitchWeaponType(weaponType);
    }
}

void ASpaceship::Attack()
{
    if (mWeaponComponent)
    {
        mWeaponComponent->Fire();
    }
}

UWeaponComponent& ASpaceship::GetWeaponComponent()
{
    ASSERT_IF(mWeaponComponent, "WeaponComponent in Actor %s is not valid!", GetActorName().c_str());
    return *mWeaponComponent.get();
}

const UWeaponComponent& ASpaceship::GetWeaponComponent() const
{
    ASSERT_IF(mWeaponComponent, "WeaponComponent in Actor %s is not valid!", GetActorName().c_str());
    return *mWeaponComponent.get();
}

} // namespace Nonsense