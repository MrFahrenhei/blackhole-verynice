#include "BlackHole.h"

#include <iostream>

BlackHole::BlackHole(const glm::vec2 position, const float mass)
    : _position(position),
      _mass(mass)
{
    this->_eventHorizon = 2.0 * _gravitationalConstant * _mass / pow(_speedOfLight, 2);
    std::cout << "Event Horizon: " << _eventHorizon << " meters\n";
}

void BlackHole::draw() const {
    glBegin(GL_TRIANGLE_FAN);
    glColor3f(0.0f, 0.0f, 1.0f);
    glVertex2f(_position.x, _position.y);
    for (int i =0; i<= 100; i++) {
        const float angle = 2.0f * PI * i / 100;
        const float x = _eventHorizon * cos(angle) + _position.x;
        const float y = _eventHorizon * sin(angle) + _position.y;
        glVertex2f(x, y);
    }
    glEnd();
}

double BlackHole::getHorizontEvent() const {
    return _eventHorizon;
}




