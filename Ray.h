#pragma once
#include <glm/glm.hpp>
#include <vector>
#include <iostream>
#include <GL/gl.h>
class Ray {
    public:
    Ray(glm::vec2(pos), glm::vec2(dir), double horizonEvent);
    void draw() const;
    void step(double horizonEvent, double lambda);
    void geodesic(double horizonEvent);
    void geodesicRHS(double rhs[4], double rs);
    void rk4Step(double dλ, double rs);
private:
    // coordenadas cartesianas //
    double x{0.0}, y{0.0};
    // coordenadas polar //
    double r{0.0}, phi {0.0};
    // velocities
    double dr{0.0}, dphi{0.0};
    double d2r{0.0}, d2phi{0.0};
    double E{0.0}, L{0.0};
    double _speedOfLight{299792458.0};
    void addState(const double a[4], const double b[4], double factor, double out[4]);
    glm::vec2 dir{0, 0};
    std::vector<glm::vec2> trails;
};