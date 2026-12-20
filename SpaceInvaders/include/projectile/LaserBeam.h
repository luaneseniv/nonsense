#pragma once
#include "projectile/Projectile.h"

namespace Nonsense
{

class ALaserBeam : public AProjectile
{
public:
    ALaserBeam(UWorld* owningWorld, AActor* owner, const FString& texturePath = "SpaceShips/T_Projectile_Laser.png");


};

} // namespace Nonsense