#include <box2d/box2d.h>

#include "framework/Actor.h"
#include "framework/Core.h"
#include "framework/MathUtility.h"
#include "framework/World.h"
#include "framework/AssetManager.h"
#include "framework/PhysicsSystem.h"


namespace Nonsense
{

AActor::AActor(UWorld* owningWorld, const FString& texturePath)
    : mOwningWorld{owningWorld}
    , mHasBeganPlay{false}
    , mActorName{NAME_NONE}
    , mPhysicsBody{b2_nullBodyId}
    , mPhysicsEnabled{false}
    , mTexture{AssetManager::Get().GetPlaceHolderTexture()}
    , mSprite{*mTexture}
    , mSensorBound{}
    , mCollisionType{ECollisionType::NONE}
    , mCollisionProfile(ECollisionType::NONE)
{
    SetTexture(texturePath);
}

AActor::~AActor()
{
    
}

void AActor::Destroy()
{
    SetEnablePhysics(false);

    UObject::Destroy();
}

void AActor::InternalBeginPlay()
{
    if(!mHasBeganPlay)
    {
        mHasBeganPlay = true;
        BeginPlay();
    }
}

void AActor::InternalTick(float deltaTime)
{
    Tick(deltaTime);
}

void AActor::BeginPlay()
{

}

void AActor::Tick(float deltaTime)
{
    if (IsActorOutOfWindow())
    {
        Destroy();
    }
}

void AActor::SetTexture(const FString& texturePath)
{
    if (texturePath.empty())
        return;

    // loads the texture from provides path
    auto newTexture = AssetManager::Get().LoadTexture(texturePath);
    if(newTexture)
    {
        mTexture = newTexture;
        // Update the texture
        mSprite.setTexture(*mTexture);
    
        UpdateActorBound();
    }
}

void AActor::UpdateActorBound()
{
    if (mTexture)
    {
        // Update texture rect
        int textureWidth = mTexture->getSize().x;
        int textureHeight = mTexture->getSize().y;
        mSprite.setTextureRect({{0, 0}, {textureWidth, textureHeight}});
        
        // update sprite's origin
        sf::Vector2f pivot = {textureWidth * 0.5f, textureHeight * 0.5f};
        mSprite.setOrigin(pivot);
    }
}

void AActor::Render(sf::RenderWindow& window)
{
    if (IsPendingDestroy())
        return;

    window.draw(mSprite);
    
    Debug_DrawColliders(window);
}

bool AActor::IsActorOutOfWindow() const
{
    float windowWidth = GetCurrentWorld()->GetWindowSize().x;
    float windowHeight = GetCurrentWorld()->GetWindowSize().y;

    float boundWidth = GetActorBound().size.x;
    float boundHeight = GetActorBound().size.y;

    if (GetActorLocation().x < -boundWidth)
    {
        return true;
    }

    if (GetActorLocation().x > windowWidth + boundWidth)
    {
        return true;
    }

    if (GetActorLocation().y < - boundHeight)
    {
        return true;
    }

    if (GetActorLocation().y > windowHeight + boundHeight)
    {
        return true;
    }

    return false;
}

#pragma region PHYSICS
void AActor::SetSensorBound(const sf::Vector2f &offset, float radius)
{
    mSensorBound.offset = offset;
    mSensorBound.radius = radius;
}

void AActor::SetEnablePhysics(bool enable, bool isBullet)
{
    mPhysicsEnabled = enable;

    if (mPhysicsEnabled)
    {
        InitializePhysics(isBullet);
    }
    else
    {
        DeinitializePhysics();
    }

}

void AActor::InitializePhysics(bool isBullet)
{
    if (B2_IS_NULL(mPhysicsBody))
    {
        mPhysicsBody = PhysicsSystem::Get().AddListener(this, isBullet);
    }
}

void AActor::DeinitializePhysics()
{
    if (B2_IS_NON_NULL(mPhysicsBody))
    {
        PhysicsSystem::Get().RemoveListener(mPhysicsBody);
    }
}

void AActor::UpdatePhysicsBodyTransform()
{
    if (b2Body_IsValid(mPhysicsBody))
    {
        b2Vec2 position = ToMeters(GetActorLocation());
    
        b2Rot rotation = b2MakeRot(Deg2Rad(GetActorRotation()));

        b2Body_SetTransform(mPhysicsBody, position, rotation);

        b2Vec2 bodyPos = b2Body_GetPosition(mPhysicsBody);
    }

}
#pragma endregion //PHYSICS

void AActor::OnActorBeginOverlap(AActor* other)
{
    // NS_LOG("Actor Begin overlapped");
    NS_LOG("Visitor %s Begin overlapped with this actor %s", other->GetActorName().c_str(), this->GetActorName().c_str());

}

void AActor::OnActorEndOverlap(AActor* other)
{
    // NS_LOG("Actor End overlapped");
    NS_LOG("Visitor %s End overlapped with this actor %s", other->GetActorName().c_str(), this->GetActorName().c_str());
}

#pragma region GET-SET
void AActor::SetActorLocation(const sf::Vector2f& newLocation)
{
        mSprite.setPosition(newLocation);
        UpdatePhysicsBodyTransform();
}

void AActor::SetActorRotation(float newRotation)
{
        mSprite.setRotation(sf::degrees(newRotation));
        UpdatePhysicsBodyTransform();
}

void AActor::AddActorLocationOffset(const sf::Vector2f& deltaLocation)
{
        SetActorLocation(GetActorLocation() + deltaLocation);
}

void AActor::AddActorRotationOffset(float deltaRotation)
{
    SetActorRotation(GetActorRotation() + deltaRotation);
}

sf::Vector2f AActor::GetActorLocation() const
{
    return mSprite.getPosition();
}

float AActor::GetActorRotation() const
{
    return mSprite.getRotation().asDegrees();
}

sf::Vector2f AActor::GetActorForwardVector() const
{
    return RotationToVector<sf::Vector2f>(GetActorRotation());
}

sf::Vector2f AActor::GetActorRightVector() const
{
    return RotationToVector<sf::Vector2f>(GetActorRotation() + 90.0f);
}

sf::FloatRect Nonsense::AActor::GetActorBound() const
{
    return mSprite.getGlobalBounds();
}

sf::Vector2f AActor::GetActorPivot() const
{
    return mSprite.getOrigin();
}
#pragma endregion // GET_SET


#pragma region DEBUG
void AActor::Debug_DrawColliders(sf::RenderWindow& window)
{
    const int shapeCount = b2Body_GetShapeCount(mPhysicsBody);
    
    if (shapeCount > 0)
    {
        b2ShapeId shapeIds[shapeCount];

        for (int i = 0; i < shapeCount; ++i)
        {
            const b2Transform bodyTransform = b2Body_GetTransform(mPhysicsBody);
    
            b2Body_GetShapes(mPhysicsBody, shapeIds, shapeCount);
    
            const b2Circle circle = b2Shape_GetCircle(shapeIds[i]);
            const b2Vec2 pos = b2TransformPoint(bodyTransform, circle.center);
            const float radius = circle.radius;
    
            PhysicsSystem::Get().Debug_DrawCircle(pos, radius, b2_colorWhite, &window);
        }
    }
}
#pragma endregion //DEBUG

} // namespace Nonsene


