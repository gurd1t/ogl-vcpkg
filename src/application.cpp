#include <application.hpp>

#include <GLFW/glfw3.h>
#include <iostream>

int Application::run() {
  if (init() != 0) {
    cleanup();
    return 1;
  }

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

  return 0;
}

void Application::render_loop() {
  while (!glfwWindowShouldClose(window)) {
    float currentFrame = static_cast<float>(glfwGetTime());
    deltaTime = currentFrame - lastFrame;
    lastFrame = currentFrame;

    glClearColor(0.2f, 0.6f, 0.7f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);
    glfwSwapBuffers(window);
    glfwPollEvents();
  }
}

void Application::cleanup() { glfwTerminate(); }
