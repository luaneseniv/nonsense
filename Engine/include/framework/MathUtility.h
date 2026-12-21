#pragma onnce
#include <SFML/System/Vector2.hpp>
#include <box2d/math_functions.h>


namespace Nonsense
{
    constexpr float PIXELS_PER_METER = 100.0f; // 1 unit of box2d = 100 units of sfml
    constexpr float SIZEOF_PIXEL = 1.0f / PIXELS_PER_METER;
    constexpr float PI = 3.14159265359f;

    inline float Deg2Rad(float degrees)
    {
        return degrees * (PI / 180.0f);
    }

    inline float Rad2Deg(float radians)
    {
        return radians * (180.0f / PI);
    }
    
    inline float ToPixels(float meters)
    {
        return meters * PIXELS_PER_METER;
    }

    inline float ToMeters(float pixels)
    {
        return pixels * SIZEOF_PIXEL;
    }
    
    // Convert to SFML Vector2f
    inline sf::Vector2f ToPixels(const b2Vec2& metersVec)
    {
        return sf::Vector2f{ToPixels(metersVec.x), ToPixels(metersVec.y)};
    }

    // Convert to Box2D b2Vec2
    inline b2Vec2 ToMeters(const sf::Vector2f& pixelsVec)
    {
        return b2Vec2{ToMeters(pixelsVec.x), ToMeters(pixelsVec.y)};
    }

    template <typename Vector2D>
    Vector2D RotationToVector(float rotation)
    {
        float rad = Deg2Rad(rotation);
        return Vector2D{std::cos(rad), std::sin(rad)};
    }

    template <typename Vector2D>
    float GetVectorLengthSqr(const Vector2D& inVec)
    {
        return Vector2D{inVec.x * inVec.x + inVec.y * inVec.y};
    }

    template <typename Vector2D>
    float GetVectorLength(const Vector2D& inVec)
    {
        return std::sqrtf(inVec.x * inVec.x + inVec.y * inVec.y); // doesn't need to be double
    }

    template <typename Vector2D>
    Vector2D& ScaleVector(Vector2D& inVec, float scaleValue)
    {
        return inVec = {inVec.x * scaleValue, inVec.y * scaleValue};
    }

    template <typename Vector2D>
    Vector2D& NormalizeVector(Vector2D& inVec)
    {
        float vectorLength = GetVectorLength<Vector2D>(inVec);
        if (vectorLength < 0.00001f) return inVec;

        ScaleVector<Vector2D>(inVec, 1.0f / vectorLength);
        
        return inVec;
    }

    template <typename T>
    T Clamp (T x, T min, T max)
    {
        if (x < min) return min;
        if (x > max) return max;
        return x;
    }

} // namespace Nonsense