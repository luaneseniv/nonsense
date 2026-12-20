#pragma once
#include <SFML/System.hpp>

#include "component/WeaponComponent.h"

namespace Nonsense
{
class ULaserComponent : public UWeaponComponent
{
public:
    ULaserComponent(AActor* owner, EWeaponType weaponType, float fireRate = 0.3f );

    virtual void ConstructWeaponData() override;

private:
    virtual void FireImpl() override;
    unsigned int weaponLevel = 1;

public: 
    void Debug_ForceWeaponLevel() override;
};

} // namespace Nonsense