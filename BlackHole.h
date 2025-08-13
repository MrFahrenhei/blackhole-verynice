#pragma once
#include <glm/glm.hpp>
#include <cmath>
#include <numbers>
#include <GL/gl.h>
constexpr float PI = std::numbers::pi;

class BlackHole {
public:
    BlackHole(glm::vec2 position, float mass);
    void draw() const;
    double getHorizontEvent() const;
private:
    glm::vec2 _position{0.0f, 0.0f};
    double _speedOfLight{299792458.0};
    double _gravitationalConstant{6.67430e-11};
    double _mass{0}, _radius{0}, _eventHorizon{0};
};
