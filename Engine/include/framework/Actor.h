#pragma once
#include <SFML/Graphics.hpp>
#include <box2d/id.h>

#include "framework/Core.h"
#include "framework/Object.h"


namespace Nonsense
{

static const FString NAME_NONE{"NONE"};

namespace ECollisionType
{
    enum
    {
        NONE    = 0,
        NEUTRAL = 1 << 1,
        ENEMY   = 1 << 3,
        PLAYER  = 1 << 4
    };
}
    
struct FSensorBound
{
    FSensorBound() : offset(sf::Vector2f{}), radius(45.0f) {}
    FSensorBound(sf::Vector2f offsetAmount, float radius) : offset(offsetAmount), radius(radius) {}
    
    sf::Vector2f offset;
    float radius;
};

class UWorld;

class AActor : public UObject
{
public:
    AActor(UWorld* owningWorld, const FString& texturePath = "");
    virtual ~AActor();
    virtual void Destroy() override;

    virtual void Tick(float deltaTime);

    // These functions are called from World class
    void InternalBeginPlay();
    void InternalTick(float deltaTime);

    void Render(sf::RenderWindow& window); // this function is called from the world's Render()

    bool IsActorOutOfWindow() const;

    void SetEnablePhysics(bool enable, bool isBullet = false);

    virtual void OnActorBeginOverlap(AActor* other);
    virtual void OnActorEndOverlap(AActor* other);

protected:
    virtual void BeginPlay();

private: // functions
    void UpdateActorBound();
    void InitializePhysics(bool isBullet);
    void DeinitializePhysics();
    void UpdatePhysicsBodyTransform();

private: // Variables
    UWorld* mOwningWorld;
    b2BodyId mPhysicsBody;

    FString mActorName;

    TSharedPtr<sf::Texture> mTexture;
    sf::Sprite mSprite;
    
    FSensorBound mSensorBound;

    bool mHasBeganPlay;
    bool mPhysicsEnabled;
    uint64 mCollisionType;
    uint64 mCollisionProfile;

public: // Getters Setters
    UWorld* GetCurrentWorld() const { return mOwningWorld; }
    FString GetActorName() const { return mActorName; }
    sf::Vector2f GetActorLocation() const;
    float GetActorRotation() const; // return rotation in degrees
    sf::Vector2f GetActorForwardVector() const;
    sf::Vector2f GetActorRightVector() const;
    sf::FloatRect GetActorBound() const;
    sf::Vector2f GetActorPivot() const;
    float GetActorRadius() const { return GetActorBound().size.x; }
    FSensorBound GetSensorBound() const { return mSensorBound; }
    uint64 GetCollisionType() const { return mCollisionType; }
    uint64 GetCollisionProfile() const { return mCollisionProfile; }

    void SetTexture(const FString& texturePath);
    void SetActorName(const FString& inName) { mActorName = inName; }
    void SetActorLocation(const sf::Vector2f& newLocation);
    void SetActorRotation(float newRotation);
    void AddActorLocationOffset(const sf::Vector2f& deltaLocation);
    void AddActorRotationOffset(float deltaRotation);
    void SetSensorBound(const sf::Vector2f& offset, float radius);
    void SetCollisionType(uint64 collisionType) { mCollisionType = collisionType; }
    void SetCollisionProfile(uint64 collisionProfile) { mCollisionProfile = collisionProfile; }

// ===================== DEBUG =====================
public:
    void Debug_DrawColliders(sf::RenderWindow& window);
};


} // namespace nonsense