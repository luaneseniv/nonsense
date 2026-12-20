#pragma once

#include <SFML/System/Clock.hpp>

#include "framework/Core.h"
#include "WeaponTypes.h"


namespace Nonsense
{
class AActor;


class UWeaponComponent
{
public:
    UWeaponComponent(AActor* owner, EWeaponType weaponType, float fireRate = 0.2f);

    virtual void ConstructWeaponData();

    void Fire();
    bool CanFire() const;
    bool IsOnCooldown() const;
    void LevelUp(EWeaponType weaponType);

protected:
    virtual void FireImpl();
    bool IsValidWeaponData() const;

protected:
    FWeaponData mWeaponData;
    
private:
    AActor* mOwner;
    unsigned int mCurrentLevel;

    sf::Clock mCooldownClock;

public:
    AActor* GetOwner() const { return mOwner; }
    unsigned int GetCurrentWeaponLevel() const { return mCurrentLevel; }

// ===================== DEBUG =====================
public: 
    virtual void Debug_ForceWeaponLevel();
};

} // namespace Nonsense