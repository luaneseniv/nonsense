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
    UWeaponComponent(AActor* owner, EWeaponType weaponType, float fireRate);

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
    unsigned int mLevel;
    unsigned int mMaxLevel;

    sf::Clock mCooldownClock;

public:
    AActor* GetOwner() const { return mOwner; }
    unsigned int GetWeaponLevel() const { return mLevel; }

// ===================== DEBUG =====================
public: 
    virtual void Debug_ForceWeaponLevel() = 0;
};

} // namespace Nonsense