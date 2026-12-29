#include "gameFramework/GameApplication.h"
#include "framework/AssetManager.h"
#include "framework/World.h"
#include "player/PlayerSpaceship.h"
#include "data/weapon/WeaponData.h"

#include "config.h"
//#include "framework/Core.h"


Nonsense::Application* GetApplication()
{
    return new Nonsense::GameApplication{};
}

namespace Nonsense
{

TWeakPtr<ASpaceship> enemyActor;

GameApplication::GameApplication()  // use sf::Style::None : frameless, no titlebar
    : Application::Application{ 1280, 720, "Space Invaders", sf::Style::Titlebar | sf::Style::Close, sf::State::Windowed, GetWindowContextSettings() }
{
    sf::ContextSettings settings;
    settings.antiAliasingLevel = 8;

    SetTargetFramerate(120.0f);
    AssetManager::Get().SetContentDirectory(GetContentDirectory());
    
#ifdef DEVELOPMENT_BUILD
    SetDrawDebug(sf::Font {GetContentDirectory() + "/fonts/JetBrainsMono-Medium.ttf"}, false);
#endif //DEVELOPMENT_BUILD

    // TEST: Create new world.
    testWorld = LoadWorld<UWorld>();

    // Test Player
    testActor = testWorld.lock()->SpawnActor<APlayerSpaceship>();
    testActor.lock()->SetActorLocation(sf::Vector2f{640.0f, 360.0f});
    // dynamic_cast<ASpaceship*>(testActor.lock().get())->SetVelocity(sf::Vector2f{0.0f, -100.0f});
    // testActor.lock()->SetSpeed(250.0f);

    enemyActor = testWorld.lock()->SpawnActor<ASpaceship>();
    enemyActor.lock()->SetActorName("Enemy");
    enemyActor.lock()->EquipWeapon(EWeaponType::Laser);
    enemyActor.lock()->SetActorTexture("SpaceShips/T_Ship_X.png");
    enemyActor.lock()->SetActorLocation({640.0f, 150.0f});
    enemyActor.lock()->SetActorRotation(60.0f);
    enemyActor.lock()->SetCollisionChannel(ECollisionChannel::ENEMY);
    enemyActor.lock()->SetCollisionProfile(ECollisionChannel::PLAYER | ECollisionChannel::PROJECTILE);

    TWeakPtr<ASpaceship> neutralActor = testWorld.lock()->SpawnActor<ASpaceship>();
    neutralActor.lock()->SetActorName("Neutral");
    neutralActor.lock()->SetActorTexture("SpaceShips/T_Ship_X.png");
    neutralActor.lock()->SetActorLocation({840.0f, 300.0f});
    neutralActor.lock()->SetCollisionChannel(ECollisionChannel::NEUTRAL);
    neutralActor.lock()->SetCollisionProfile(ECollisionChannel::PLAYER);

}

GameApplication::~GameApplication()
{

}

void GameApplication::Tick(float deltaTime)
{
    // if (!enemyActor.expired())
    // {
    //     enemyActor.lock()->Attack();
    // }
}

sf::ContextSettings GameApplication::GetWindowContextSettings()
{
    sf::ContextSettings settings;
    settings.antiAliasingLevel = 8;
    return settings;
}

} // namespace Nonsense