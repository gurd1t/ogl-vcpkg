#pragma once

#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <memory>

#include <shader.hpp>

class Application {
public:
  GLFWwindow *window;

  float deltaTime = 0.0f;
  float lastFrame = 0.0f;

  int run();

private:
  int init();
  void setup_shaders();
  void setup_cube();
  void create_cone();
  void render_loop();
  void cleanup();

  std::unique_ptr<Shader> cubeShader;
  unsigned int cubeVAO = 0;
  unsigned int cubeVBO = 0;
  unsigned int cubeEBO = 0;
  unsigned int coneVAO = 0;
  unsigned int coneVBO = 0;
  unsigned int coneEBO = 0;
};
