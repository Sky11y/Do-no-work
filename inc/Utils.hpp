#pragma once
#include <SFML/System/Vector2.hpp>
#include <cmath>

namespace Math {
    inline float lengthSquared(const sf::Vector2f& v) {
        return v.x * v.x + v.y * v.y;
    }

    inline float length(const sf::Vector2f& v) {
        return std::sqrt(lengthSquared(v));
    }

    inline sf::Vector2f normalize(const sf::Vector2f& v) {
        float len = length(v);
        return len > 0 ? v / len : sf::Vector2f(0.f, 0.f);
    }

    inline float distance(const sf::Vector2f& a, const sf::Vector2f& b) {
        return length(b - a);
    }

    inline float distanceSquared(const sf::Vector2f& a, const sf::Vector2f& b) {
        return lengthSquared(b - a);
    }

    inline float dot(const sf::Vector2f& a, const sf::Vector2f& b) {
        return a.x * b.x + a.y * b.y;
    }
}


