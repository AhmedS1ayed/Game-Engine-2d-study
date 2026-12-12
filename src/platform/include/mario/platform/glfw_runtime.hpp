#pragma once

namespace mario::platform {

/// Process-wide GLFW init/terminate owner. Construct once before any Window.
class GlfwRuntime {
public:
  GlfwRuntime();
  ~GlfwRuntime();

  GlfwRuntime(const GlfwRuntime&) = delete;
  GlfwRuntime& operator=(const GlfwRuntime&) = delete;
  GlfwRuntime(GlfwRuntime&&) = delete;
  GlfwRuntime& operator=(GlfwRuntime&&) = delete;
};

}  // namespace mario::platform
