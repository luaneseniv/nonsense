#include <box2d/box2d.h>
#include <SFML/System/Vector2.hpp>

#include "framework/PhysicsSystem.h"
#include "framework/Actor.h"
#include "framework/MathUtility.h"

//test
#include "SFML/Graphics.hpp"


namespace Nonsense
{

PhysicsSystem& PhysicsSystem::Get()
{
    static PhysicsSystem instance;
    return instance;
}

void PhysicsSystem::Tick(float deltaTime)
{
    ProcessPendingRemoveListeners();
    b2World_Step(mPhysicsWorldId, deltaTime, mSubSteps);

    b2SensorEvents sensorEvents = b2World_GetSensorEvents(mPhysicsWorldId);

    OnBeginOverlapEvents(sensorEvents);
    OnEndOverlapEvents(sensorEvents);
}

b2BodyId PhysicsSystem::AddListener(AActor* listener, bool isBullet)
{
    if (!listener || listener->IsPendingDestroy())
    {
        return b2_nullBodyId;
    }

    // box2d uses meter
    b2Vec2 listenerLocation = ToMeters(listener->GetActorLocation());

    // inits the body definition for the listener
    b2BodyDef bodyDef   = b2DefaultBodyDef();
    bodyDef.type        = b2_dynamicBody;
    bodyDef.userData    = reinterpret_cast<void*>(listener);
    bodyDef.isBullet    = isBullet;
    bodyDef.position    = listenerLocation;
    bodyDef.rotation    = b2MakeRot(Deg2Rad(listener->GetActorRotation()));

    // Creates body ID from the body
    b2BodyId bodyId = b2CreateBody(mPhysicsWorldId, &bodyDef);

    // Creates circle collider shape
    // float radius = ToMeters(listener->GetActorRadius());
    FSensorBound sensorBound = listener->GetSensorBound();
    b2Circle circle;
    circle.center = ToMeters(sensorBound.offset);
    circle.radius = ToMeters(sensorBound.radius);

    
    // Shape definitions
    b2ShapeDef shapeDef          = b2DefaultShapeDef();
    shapeDef.density             = 1.0f;
    shapeDef.material.friction   = 0.3f;
    shapeDef.isSensor            = true;
    shapeDef.enableSensorEvents  = true;
    shapeDef.filter.categoryBits = listener->GetCollisionChannel();
    shapeDef.filter.maskBits     = listener->GetCollisionProfile();
    
    b2ShapeId shapeId = b2CreateCircleShape(bodyId, &shapeDef, &circle);

    return bodyId;
}

void PhysicsSystem::RemoveListener(b2BodyId& listenerBody)
{
    if (b2Body_IsValid(listenerBody))
    {
        mPendingRemoveListeners.push_back(listenerBody);
        listenerBody = b2_nullBodyId;
    }
}

void PhysicsSystem::OnBeginOverlapEvents(const b2SensorEvents& sensorEvents)
{
    if (sensorEvents.beginCount > 0)
    {
        for (int i = 0; i < sensorEvents.beginCount; ++i)
        {
            const b2SensorBeginTouchEvent& event = sensorEvents.beginEvents[i];

            AActor* sensorActor = reinterpret_cast<AActor*>(b2Body_GetUserData(b2Shape_GetBody(event.sensorShapeId)));
            AActor* visitorActor = reinterpret_cast<AActor*>(b2Body_GetUserData(b2Shape_GetBody(event.visitorShapeId)));
            
            if (sensorActor && !sensorActor->IsPendingDestroy())
            {
                sensorActor->OnActorBeginOverlap(visitorActor);
            }

        /* if 2 shapes are sensor, this will be a duplicate calls
            if (visitorActor && !visitorActor->IsPendingDestroy())
            {
                visitorActor->OnActorBeginOverlap(sensorActor);
            }
        */
        }
    }
}
void PhysicsSystem::OnEndOverlapEvents(const b2SensorEvents& sensorEvents)
{
    if(sensorEvents.endCount > 0)
    {
        for (int i = 0; i < sensorEvents.endCount; ++i)
        {
            const b2SensorEndTouchEvent& event = sensorEvents.endEvents[i];

            if (b2Shape_IsValid(event.sensorShapeId) && b2Shape_IsValid(event.visitorShapeId))
            {
                AActor* sensorActor = reinterpret_cast<AActor*>(b2Body_GetUserData(b2Shape_GetBody(event.sensorShapeId)));
                AActor* visitorActor = reinterpret_cast<AActor*>(b2Body_GetUserData(b2Shape_GetBody(event.visitorShapeId)));
    
                if (sensorActor && !sensorActor->IsPendingDestroy())
                {
                    sensorActor->OnActorEndOverlap(visitorActor);
                }
            /*   
                if (visitorActor && !visitorActor->IsPendingDestroy())
                {
                    visitorActor->OnActorEndOverlap(actor1);
                }
            */
            }
        }
    }
}

PhysicsSystem::PhysicsSystem()
    : mPhysicsWorldId{b2_nullWorldId}
    , mSubSteps{4}         // initial sub-step = 4 regarding the documentation
    , mPendingRemoveListeners{}
    , Debug_mDraw{}
{
    CreateWorld();
}

PhysicsSystem::~PhysicsSystem()
{
    // destroy the world and everything inside the world.
    b2DestroyWorld(mPhysicsWorldId);
    mPhysicsWorldId = b2_nullWorldId;
}

void PhysicsSystem::CreateWorld()
{
    // check if there's an exised world
    if (B2_IS_NON_NULL(mPhysicsWorldId))
    {
        b2DestroyWorld(mPhysicsWorldId);
        mPhysicsWorldId= b2_nullWorldId;
    }

    // create new world
    b2WorldDef worldDef = b2DefaultWorldDef();
    worldDef.gravity = b2Vec2_zero;
    mPhysicsWorldId = b2CreateWorld(&worldDef);

}

void PhysicsSystem::ProcessPendingRemoveListeners()
{
    if (mPendingRemoveListeners.size() == 0)
        return;

    for (auto& body : mPendingRemoveListeners)
    {
        b2DestroyBody(body);
    }

    mPendingRemoveListeners.clear();
}

#pragma region DEBUG
void PhysicsSystem::Debug_InitDrawer(sf::RenderWindow &window)
{
    Debug_mDraw = b2DefaultDebugDraw();
    Debug_mDraw.drawShapes = true;

    Debug_mDraw.DrawCircleFcn = Debug_DrawCircle;
    Debug_mDraw.context = &window;
}

void PhysicsSystem::Debug_DrawCircle(b2Vec2 center, float radius, b2HexColor color, void* context) 
{
    const auto window = reinterpret_cast<sf::RenderWindow*>(context);

    sf::Vector2f location{ (center.x - radius) * 100.0f, (center.y - radius)  * 100.0f};

    sf::CircleShape circle(radius * 100.0f);
    circle.setFillColor(sf::Color::Transparent);
    // circle.setOutlineColor(sf::Color{(color & 0xFFFFFF00) | 0x66});
    circle.setOutlineColor(sf::Color::White);
    circle.setOutlineThickness(1.0f);
    circle.setPosition(location);

    window->draw(circle);
}

void PhysicsSystem::Debug_Draw()
{
    b2World_Draw(mPhysicsWorldId, &Debug_mDraw);
}
#pragma endregion //DEBUG

} // namespace Nonsense