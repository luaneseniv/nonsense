#pragma once

#include <SFML/System/Clock.hpp>

#include "framework/Core.h"
#include "data/weapon/WeaponData.h"


namespace Nonsense
{
class AActor;


class UWeaponComponent
{
public:
    UWeaponComponent(AActor* owner, EWeaponType weaponType);
    virtual ~UWeaponComponent() = default;

    void Fire();
    bool CanFire() const;
    bool IsOnCooldown() const;
    void LevelUp(EWeaponType weaponType);
    void SwitchWeaponType(EWeaponType newWeaponType);

protected:
    void FireImpl();
    bool IsValidWeaponData() const;

protected:
    TSharedPtr<const FWeaponData> mWeaponData = nullptr;
    
private:
    AActor* mOwner;
    uint8 mCurrentLevel;

    sf::Clock mCooldownClock;

public:
    AActor* GetOwner() const { return mOwner; }
    uint8 GetCurrentWeaponLevel() const { return mCurrentLevel; }

// ===================== DEBUG =====================
public: 
    void Debug_ForceWeaponLevel();
};

} // namespace Nonsense