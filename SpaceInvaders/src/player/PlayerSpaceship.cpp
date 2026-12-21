#include "player/PlayerSpaceship.h"
#include "framework/World.h"
#include "component/WeaponComponent.h"

namespace Nonsense
{
APlayerSpaceship::APlayerSpaceship(UWorld* owningWorld, const FString& texturePath)
    : ASpaceship{owningWorld, texturePath}
    , mMovementInput{}
    , mWeaponComponent{ MakeUniquePtr<UWeaponComponent>(this, EWeaponType::Laser) }
{
    SetActorName("Player");
    SetSensorBound(sf::Vector2f{-15.0f, 0.0f}, 45.0f);
    SetCollisionType(ECollisionType::PLAYER);
    SetCollisionProfile(ECollisionType::ENEMY | ECollisionType::NEUTRAL);
}

APlayerSpaceship::~APlayerSpaceship()
{
    
}

void APlayerSpaceship::Tick(float deltaTime)
{
    // Movement updating will be happened in the base class
    ASpaceship::Tick(deltaTime);

    HandleInput();
    ConsumeInput();

    if (mWeaponComponent)
        mWeaponComponent->Debug_ForceWeaponLevel();
}

void APlayerSpaceship::HandleInput()
{
    ResetMovementInput();

    // Vertical
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W))
    {
        mMovementInput.y = -1.0f;
    }
    else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S))
    {
        mMovementInput.y = 1.0f;
    }

    // Horizontal
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A))
    {
        mMovementInput.x = -1.0f;
    }
    else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D))
    {
        mMovementInput.x = 1.0f;
    }

    ClampInput();
    NormalizeVector<sf::Vector2f>(mMovementInput);

    ///////////////////////
    // Attack
    if (sf::Mouse::isButtonPressed(sf::Mouse::Button::Left))
    {
        Attack();
    }
}

void APlayerSpaceship::ConsumeInput()
{
    SetVelocity(mMovementInput * GetSpeed());
}

void APlayerSpaceship::ClampInput()
{
    if (GetActorLocation().y <= 0.0f && mMovementInput.y < 0.0f)
    {
        mMovementInput.y = 0.0f;
    }
    if (GetActorLocation().y >= GetCurrentWorld()->GetWindowSize().y && mMovementInput.y > 0.0f)
    {
        mMovementInput.y = 0.0f;
    }
    if (GetActorLocation().x <= 0.0f && mMovementInput.x < 0.0f)
    {
        mMovementInput.x = 0.0f;
    }
    if (GetActorLocation().x >= GetCurrentWorld()->GetWindowSize().x && mMovementInput.x > 0.0f)
    {
        mMovementInput.x = 0.0f;
    }
}

void APlayerSpaceship::ResetMovementInput()
{
    mMovementInput.x = 0.0f;
    mMovementInput.y = 0.0f;
}

void APlayerSpaceship::Attack()
{
    if (mWeaponComponent)
    {
        mWeaponComponent->Fire();
    }
}

UWeaponComponent& APlayerSpaceship::GetWeaponComponent()
{
    assertf(mWeaponComponent, "WeaponComponent is not valid!");
    return *mWeaponComponent.get();
}

const UWeaponComponent& APlayerSpaceship::GetWeaponComponent() const
{
    assertf(mWeaponComponent, "WeaponComponent is not valid!");
    return *mWeaponComponent.get();
}

} // namespace Nonsense
