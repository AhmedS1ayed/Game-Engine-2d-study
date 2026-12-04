#include "mario/platform/window.hpp"

#include "mario/platform/glfw_runtime.hpp"

#include <glad/glad.h>

#include <GLFW/glfw3.h>

#include <stdexcept>
#include <utility>

namespace mario::platform {

GlfwRuntime::GlfwRuntime() {
  if (glfwInit() != GLFW_TRUE) {
    throw std::runtime_error("Failed to initialize GLFW");
  }
}

GlfwRuntime::~GlfwRuntime() {
  glfwTerminate();
}

Window::Window(const Config& config) {
  glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, config.gl_major);
  glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, config.gl_minor);
  glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
  glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GLFW_TRUE);

  window_ = glfwCreateWindow(config.width, config.height, config.title, nullptr, nullptr);
  if (window_ == nullptr) {
    throw std::runtime_error("Failed to create GLFW window");
  }

  glfwMakeContextCurrent(window_);
  glfwSwapInterval(1);

  if (gladLoadGLLoader(reinterpret_cast<GLADloadproc>(glfwGetProcAddress)) == 0) {
    glfwDestroyWindow(window_);
    window_ = nullptr;
    throw std::runtime_error("Failed to load OpenGL via glad");
  }
}

Window::~Window() {
  if (window_ != nullptr) {
    glfwDestroyWindow(window_);
    window_ = nullptr;
  }
}

Window::Window(Window&& other) noexcept : window_(std::exchange(other.window_, nullptr)) {}

Window& Window::operator=(Window&& other) noexcept {
  if (this != &other) {
    if (window_ != nullptr) {
      glfwDestroyWindow(window_);
    }
    window_ = std::exchange(other.window_, nullptr);
  }
  return *this;
}

bool Window::shouldClose() const {
  return glfwWindowShouldClose(window_) == GLFW_TRUE;
}

void Window::setShouldClose(bool value) {
  glfwSetWindowShouldClose(window_, value ? GLFW_TRUE : GLFW_FALSE);
}

void Window::swapBuffers() {
  glfwSwapBuffers(window_);
}

void Window::pollEvents() {
  glfwPollEvents();
}

int Window::framebufferWidth() const {
  int width = 0;
  int height = 0;
  glfwGetFramebufferSize(window_, &width, &height);
  return width;
}

int Window::framebufferHeight() const {
  int width = 0;
  int height = 0;
  glfwGetFramebufferSize(window_, &width, &height);
  return height;
}

}  // namespace mario::platform
