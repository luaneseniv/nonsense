#include "projectile/LaserBeam.h"


namespace Nonsense
{

ALaserBeam::ALaserBeam(UWorld *owningWorld, AActor *owner, const FString &texturePath)
    : AProjectile{owningWorld, owner, texturePath}
{
    SetSensorBound(sf::Vector2f{}, 6.0f);
}


}// namespace Nonsense
