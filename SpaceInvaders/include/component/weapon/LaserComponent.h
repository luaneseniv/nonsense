#pragma once
#include <SFML/System.hpp>

#include "component/WeaponComponent.h"

namespace Nonsense
{
class ULaserComponent : public UWeaponComponent
{
public:
    ULaserComponent(AActor* owner, float fireRate = 0.1f );


private:
    virtual void FireImpl() override;

private:
    sf::Clock mCooldownClock;
    float mFireRate;

};

} // namespace Nonsense