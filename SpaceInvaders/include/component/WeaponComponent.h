#pragma once

#include <SFML/System/Clock.hpp>

#include "framework/Core.h"


namespace Nonsense
{
class AActor;


class UWeaponComponent
{
public:
    UWeaponComponent(AActor* owner);

    void Fire();
    bool CanFire() const;
    bool IsOnCooldown() const;

protected:
    virtual void FireImpl();

private:
    AActor* mOwner;
    uint8_t mWeaponLevel;

    sf::Clock mCooldownClock;
    float mFireRate;

public:
    AActor* GetOwner() const { return mOwner; }
};

} // namespace Nonsense