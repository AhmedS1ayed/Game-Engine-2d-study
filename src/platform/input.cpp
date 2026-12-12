#include "mario/platform/input.hpp"

#include "mario/platform/window.hpp"

#include <GLFW/glfw3.h>

namespace mario::platform {

InputState pollInput(const Window& window) {
  InputState state;
  GLFWwindow* handle = window.handle();
  state.escape = glfwGetKey(handle, GLFW_KEY_ESCAPE) == GLFW_PRESS;
  return state;
}

}  // namespace mario::platform
