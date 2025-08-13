#include "Ray.h"


Ray::Ray(const glm::vec2 pos, const glm::vec2 dir, const double horizonEvent):
x(pos.x),
y(pos.y),
dir(dir),
r(sqrt(pos.x * pos.x + pos.y * pos.y)),
phi(atan2(pos.y, pos.x)),
dr(dir.x),
dphi(dir.y)
{
    // this->r = sqrt(pow(x,2) + pow(y,2));
    this->r = hypot(x, y); // return sqrt(x*x + y*y);
    this->phi = atan2(y, x);
    // this->dr = _speedOfLight * cos(this->phi) + this->dir.y * sin(this->phi);
    // this->dphi = (-_speedOfLight * sin(this->phi) + this->dir.y * cos(this->phi)) / this->r;
    dr = dir.x * cos(phi) + dir.y * sin(phi); // m/s
    dphi  = ( -dir.x * sin(phi) + dir.y * cos(phi) ) / r;

    L = r*r * dphi;
    double f = 1.0 - horizonEvent/r;
    double dt_dλ = sqrt( (dr*dr)/(f*f) + (r*r*dphi*dphi)/f );
    E = f * dt_dλ;

    trails.push_back({x, y});
}

void Ray::draw() const {
    glPointSize(2.0f);
    glColor3f(1.0f, 0.0f, 0.0f);
    glBegin(GL_POINTS);
    glVertex2f(this->x, this->y);
    glEnd();

    if (trails.size() >= 2) {
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glLineWidth(1.0f);
        glBegin(GL_LINE_STRIP);
        for (size_t i = 0; i < trails.size(); i++) {
            float alpha = static_cast<float>(i) / static_cast<float>(trails.size() - 1);
            glColor4f(1.0f, 1.0f, 1.0f, std::max(alpha, 0.05f));
            glVertex2f(trails[i].x, trails[i].y);
        }
        glEnd();
        glDisable(GL_BLEND);
    }

}

void Ray::step(double horizonEvent, double lambda) {
    // this->r = hypot(x, y);
    if (this->r <= horizonEvent) {
        return;
    }
    rk4Step(lambda, horizonEvent);
    // this->dr += this->d2r * lambda;
    // this->dphi += this->d2phi * lambda;
    // this->r += this->dr * lambda;
    // this->phi += this->dphi * lambda;
    x = cos(this->phi) * this->r;
    y = sin(this->phi) * this->r;
    // x += dir.x * _speedOfLight;
    // y += dir.y * _speedOfLight;
    trails.emplace_back(x, y);
}

void Ray::geodesic(double horizonEvent) {
    double gravAcc = (_speedOfLight * _speedOfLight * horizonEvent) / (2.0 * this->r * this->r);
    double d2r = this->r * this->dphi * this->dphi - gravAcc;
    double d2phi = -2.0 * this->dr * this->dphi / this->r;
    this->d2r = d2r;
    this->d2phi = d2phi;
}

void Ray::rk4Step(double dλ, double rs) {
    double y0[4] = {r, phi, dr, dphi};
    double k1[4], k2[4], k3[4], k4[4], temp[4];

    geodesicRHS(k1, rs);
    addState(y0, k1, dλ / 2.0, temp);
    Ray r2 = *this;
    r2.r = temp[0];
    r2.phi = temp[1];
    r2.dr = temp[2];
    r2.dphi = temp[3];
    r2.geodesicRHS(k2, rs);

    addState(y0, k2, dλ / 2.0, temp);
    Ray r3 = *this;
    r3.r = temp[0];
    r3.phi = temp[1];
    r3.dr = temp[2];
    r3.dphi = temp[3];
    r3.geodesicRHS(k3, rs);

    addState(y0, k3, dλ, temp);
    Ray r4 = *this;
    r4.r = temp[0];
    r4.phi = temp[1];
    r4.dr = temp[2];
    r4.dphi = temp[3];
    r4.geodesicRHS(k4, rs);

    r += (dλ / 6.0) * (k1[0] + 2 * k2[0] + 2 * k3[0] + k4[0]);
    phi += (dλ / 6.0) * (k1[1] + 2 * k2[1] + 2 * k3[1] + k4[1]);
    dr += (dλ / 6.0) * (k1[2] + 2 * k2[2] + 2 * k3[2] + k4[2]);
    dphi += (dλ / 6.0) * (k1[3] + 2 * k2[3] + 2 * k3[3] + k4[3]);
}

void Ray::addState(const double a[4], const double b[4], double factor, double out[4]) {
    for (int i = 0; i < 4; i++)
        out[i] = a[i] + b[i] * factor;
}

void Ray::geodesicRHS(double rhs[4], double rs) {
    double f = 1.0 - rs / r;

    // dr/dλ = dr
    rhs[0] = dr;
    // dφ/dλ = dphi
    rhs[1] = dphi;

    // d²r/dλ² de Schwarzschild nulo geodesic:
    double dt_dλ = E / f;
    rhs[2] =
            -(rs / (2 * r * r)) * f * (dt_dλ * dt_dλ)
            + (rs / (2 * r * r * f)) * (dr * dr)
            + (r - rs) * (dphi * dphi);

    // d²φ/dλ² = -2*(dr * dphi) / r
    rhs[3] = -2.0 * dr * dphi / r;
}
