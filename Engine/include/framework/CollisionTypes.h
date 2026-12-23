#pragma once

namespace ECollisionChannel
{
    enum
    {
        NONE        = 0,
        NEUTRAL     = 1 << 1,
        PROJECTILE  = 1 << 2,
        ENEMY       = 1 << 3,
        PLAYER      = 1 << 4
    };
}
    
struct FSensorBound
{
    FSensorBound()
        : offset(sf::Vector2f{}), radius(45.0f)
    {}

    FSensorBound(sf::Vector2f offsetAmount, float radius)
        : offset(offsetAmount), radius(radius)
    {}
    
    sf::Vector2f offset;
    float radius;
};
/* 
struct FSensorBound_Circle
{

};

struct FSensorBound_Rect
{

}; */