#pragma once

#include <glad/glad.h>
#include <GLFW/glfw3.h>

class Application {
public:
  GLFWwindow *window;

  float deltaTime = 0.0f;
  float lastFrame = 0.0f;

  int run();

private:
  int init();
  void render_loop();
  void cleanup();
};
