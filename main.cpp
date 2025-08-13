#include "BlackHole.h"
#include "Engine.h"
#include "Ray.h"
#include <vector>
#define blackHoleMass 8.54e36
#define lightSpeed 299792458.0
Engine _engine;
auto SgrA = new BlackHole(glm::vec2(0.0f, 0.0f), blackHoleMass);
std::vector<Ray> rays;

int main() {
    double horizontEvent = SgrA->getHorizontEvent();
    for (float y = -_engine.getHeight(); y < _engine.getHeight(); y += 1e10) {
    // for (int i = 0; i < 32; ++i) {
        glm::vec2 origin(-1e11, y);
        // glm::vec2 dir(lightSpeed, 0.0);
        glm::vec2 dir(lightSpeed, y * 1e-3f);
        rays.emplace_back(Ray(origin, dir, horizontEvent));
        // rays.emplace_back(Ray(glm::vec2(-1e11, y), glm::vec2(1.0, 0.0), horizontEvent));
    }
    while (!glfwWindowShouldClose(_engine.getWindow())) {
        _engine.run();
        SgrA->draw();
        for (auto& ray : rays) {
            ray.step(horizontEvent, 1.5f);
            ray.draw();
        }
        glfwSwapBuffers(_engine.getWindow());
        glfwPollEvents();
    }
    return 0;
}