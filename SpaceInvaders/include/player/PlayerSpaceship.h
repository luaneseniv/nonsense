#pragma once
#include "spaceship/Spaceship.h"

namespace Nonsense
{

class APlayerSpaceship final : public ASpaceship
{
public:
    APlayerSpaceship(UWorld* owningWorld, const FString& texturePath = "SpaceShips/T_SpaceShip_v1.png");
    ~APlayerSpaceship();

    void Tick(float deltaTime) override;

private:
    void HandleInput();
    void ConsumeInput();
    void ClampInput();
    void ResetMovementInput();

private:
    sf::Vector2f mMovementInput;

};

} // namespace Nonsense