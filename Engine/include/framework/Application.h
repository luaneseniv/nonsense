#pragma once
#include <SFML/Graphics.hpp>

#include "framework/Core.h"

namespace Nonsense
{
class UWorld;

class Application
{
public:
    Application(uint32 windowWidth, uint32 windowHeight,const FString& title, uint32 style, sf::State state = sf::State::Windowed, const sf::ContextSettings& settings = {});
    ~Application();
    void Run();

    // Template function for creating new world from a specific world type.
    template <typename WorldType>
    TWeakPtr<WorldType> LoadWorld();
    
    
private:
    void InternalRender();
    void InternalTick(float deltaTime);
    virtual void Tick(float deltaTime);
    virtual void Render();

private:
    sf::RenderWindow mWindow;

    float mTargetFrameRate;
    sf::Clock mTickClock;

    // Asset cleaning cycle
    float mCleanCycleIterval;
    sf::Clock mCleanCycleClock;

    TSharedPtr<UWorld> mCurrentWorld;

public: // getters setters
    sf::Vector2u GetWindowSize() const;
    TSharedPtr<UWorld> GetCurrentWorld() const { return mCurrentWorld; }

    void SetTargetFramerate(float newFramerate);

// ===================== DEBUG =====================
#ifdef DEVELOPMENT_BUILD
private:
    float accumulator = 0.0f;
    float mFPS = 0.0f;
    int mFrameCount = 0;
    bool mDrawDebug;

    sf::Clock testClock;
    TOptional<sf::Text> mFpsText;
    sf::Font mFont;

    void Debug_ShowFPS();

public:
    void SetDrawDebug(const sf::Font& font, bool isEnabled = false) { mFont = font; mDrawDebug = isEnabled; }
    void SetDrawDebug(sf::Font&& font, bool isEnabled = false) { mFont = MoveTemp(font); mDrawDebug = isEnabled; }
#endif //DEVELOPMENT_BUILD
};

template <typename WorldType>
TWeakPtr<WorldType> Application::LoadWorld()
{
    TSharedPtr<WorldType> newWorld{ new WorldType{this} };
    mCurrentWorld = newWorld;
    return newWorld;
}

} // namespace Nonsense
