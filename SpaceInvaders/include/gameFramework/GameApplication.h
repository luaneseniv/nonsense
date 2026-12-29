#pragma once
#include <framework/Application.h>


namespace Nonsense
{

// struct sf::ContextSettings;

class GameApplication : public Application
{
public:
    GameApplication();
    ~GameApplication();

protected:
    virtual void Tick(float deltaTime) override;
    

private:
    static sf::ContextSettings GetWindowContextSettings();

private:
    // testing
    TWeakPtr<class UWorld> testWorld;
    TWeakPtr<class APlayerSpaceship> testActor;

};

} // namespace Nonsense