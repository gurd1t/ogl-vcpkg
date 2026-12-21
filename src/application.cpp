#include "shader.hpp"
#include <application.hpp>

#include <GLFW/glfw3.h>
#include <iostream>
#include <numbers>
#include <vector>

int Application::run() {
  if (init() != 0) {
    cleanup();
    return 1;
  }

  setup_shaders();
  // setup_cube();
  create_cone();
  render_loop();
  cleanup();
  return 0;
}

void framebuffer_size_callback(GLFWwindow *window, const int width,
                               const int height) {
  glViewport(0, 0, width, height);
}

int Application::init() {
  if (!glfwInit()) {
    std::cout << "Failed to initialize GLFW." << std::endl;
    return -1;
  }

  glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
  glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 6);
  glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

  window = glfwCreateWindow(800, 600, "glfw", nullptr, nullptr);

  if (!window) {
    std::cout << "Failed to create GLFW window." << std::endl;
    glfwTerminate();
    return -1;
  }

  glfwMakeContextCurrent(window);

  glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
  // glfwSetCursorPosCallback(window, mouse_callback);
  // glfwSetScrollCallback(window, scroll_callback);
  // glfwSetMouseButtonCallback(window, mouse_button_callback);

  // init glad
  if (!gladLoadGLLoader(reinterpret_cast<GLADloadproc>(glfwGetProcAddress))) {
    std::cout << "Failed to initialize GLAD." << std::endl;
    return -1;
  }

  glEnable(GL_DEPTH_TEST);
  return 0;
}

void Application::setup_shaders() {
  cubeShader =
      std::make_unique<Shader>("shaders/cube.vs.glsl", "shaders/cube.fs.glsl");
}

void Application::create_cone() {
  std::vector<float> vertices;
  std::vector<unsigned int> indices;

  // Apex
  vertices.push_back(0.0f);
  vertices.push_back(1.0f);
  vertices.push_back(0.0f);

  const int segments = 32;
  for (int i = 0; i < segments; i++) {
    float angle = 2.0f * std::numbers::pi * i / segments;
    float x = std::sin(angle);
    float y = std::cos(angle);
    vertices.push_back(x);
    vertices.push_back(-1.0f);
    vertices.push_back(y);
  }

  for (int i = 0; i < segments; i++) {
    indices.push_back(0);                      // apex
    indices.push_back(1 + i);                  // current base vertex
    indices.push_back(1 + (i + 1) % segments); // next base vertex (wraps)
  }

  glGenVertexArrays(1, &coneVAO);
  glGenBuffers(1, &coneVBO);
  glGenBuffers(1, &coneEBO);

  glBindVertexArray(coneVAO);

  glBindBuffer(GL_ARRAY_BUFFER, coneVBO);
  glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(float),
               vertices.data(), GL_STATIC_DRAW);

  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, coneEBO);
  glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(unsigned int),
               indices.data(), GL_STATIC_DRAW);

  glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), nullptr);
  glEnableVertexAttribArray(0);

  glBindVertexArray(0);
}

void Application::setup_cube() {
  constexpr float vertices[] = {
      -0.5f, -0.5f, -0.5f, // 0: near bottom left
      0.5f,  -0.5f, -0.5f, // 1: near bottom right
      0.5f,  0.5f,  -0.5f, // 2: near top right
      -0.5f, 0.5f,  -0.5f, // 3: near top left
      -0.5f, -0.5f, 0.5f,  // 4: far bottom left
      0.5f,  -0.5f, 0.5f,  // 5: far bottom right
      0.5f,  0.5f,  0.5f,  // 6: far top right
      -0.5f, 0.5f,  0.5f,  // 7: far top left
  };

  // counter-clockwise when seen from outside the cube
  constexpr unsigned int indices[] = {
      0, 1, 2, 2, 3, 0, // near
      5, 4, 7, 7, 6, 5, // far
      4, 0, 3, 3, 7, 4, // left
      1, 5, 6, 6, 2, 1, // right
      3, 2, 6, 6, 7, 3, // top
      4, 5, 1, 1, 0, 4, // bottom
  };

  glGenVertexArrays(1, &cubeVAO);
  glGenBuffers(1, &cubeVBO);
  glGenBuffers(1, &cubeEBO);

  glBindVertexArray(cubeVAO);

  glBindBuffer(GL_ARRAY_BUFFER, cubeVBO);
  glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, cubeEBO);
  glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices,
               GL_STATIC_DRAW);

  glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), nullptr);
  glEnableVertexAttribArray(0);

  glBindVertexArray(0);
}

void Application::render_loop() {
  while (!glfwWindowShouldClose(window)) {
    float currentFrame = static_cast<float>(glfwGetTime());
    deltaTime = currentFrame - lastFrame;
    lastFrame = currentFrame;

    glClearColor(0.2f, 0.6f, 0.7f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    cubeShader->use();
    glBindVertexArray(coneVAO);
    glDrawElements(GL_TRIANGLES, 3 * 36, GL_UNSIGNED_INT, nullptr);

    glfwSwapBuffers(window);
    glfwPollEvents();
  }
}

void Application::cleanup() { glfwTerminate(); }
