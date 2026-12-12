#include "mario/platform/time.hpp"

#include <GLFW/glfw3.h>

namespace mario::platform {

double nowSeconds() {
  return glfwGetTime();
}

double deltaSeconds(double previous_seconds) {
  return nowSeconds() - previous_seconds;
}

}  // namespace mario::platform
