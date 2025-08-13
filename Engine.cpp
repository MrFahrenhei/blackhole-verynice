#include "Engine.h"

Engine::Engine() {
    if (!glfwInit()) {
        std::cerr << "Failed to initialize GLFW3" << std::endl;
        exit(EXIT_FAILURE);
    }
    this->_window=glfwCreateWindow(this->_widthScreen, this->_heightScreen, "Gravity Simulation", nullptr, nullptr);
    if (!this->_window) {
        std::cerr << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        exit(EXIT_FAILURE);
    }
    glfwMakeContextCurrent(this->_window);
    glViewport(0, 0, this->_widthScreen, this->_heightScreen);
}

void Engine::run() const {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    const double _left = -_width + _offsetX;
    const double _right = _width + _offsetX;
    const double _bottom = -_height + _offsetY;
    const double _top = _height + _offsetY;
    glOrtho(_left, _right, _bottom, _top, -1, 1);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

GLFWwindow* Engine::getWindow() const {
    return _window;
}

float Engine::getWidth() const {
    return _width;
}

float Engine::getHeight() const {
    return _height;
}

