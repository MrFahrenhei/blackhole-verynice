#pragma once
#include <GLFW/glfw3.h>
#include <iostream>
#include <bits/ostream.tcc>
class Engine {
    public:
        Engine();
        void run() const;
        GLFWwindow* getWindow() const;
        float getWidth() const;
        float getHeight() const;
    private:
        int _widthScreen {800}, _heightScreen {600};
        float _width {1e11};
        float _height {7.5e10};
        float _offsetX {0.0f}, _offsetY {0.0f};
        GLFWwindow* _window;
};