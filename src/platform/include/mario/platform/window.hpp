#pragma once

struct GLFWwindow;

namespace mario::platform {

/// RAII GLFW window + OpenGL context. Move-only; destroys the window on exit.
class Window {
public:
  struct Config {
    int width = 1280;
    int height = 720;
    const char* title = "Mario 2D Engine Study";
    int gl_major = 3;
    int gl_minor = 3;
  };

  explicit Window(const Config& config);
  ~Window();

  Window(const Window&) = delete;
  Window& operator=(const Window&) = delete;
  Window(Window&& other) noexcept;
  Window& operator=(Window&& other) noexcept;

  [[nodiscard]] bool shouldClose() const;
  void setShouldClose(bool value);
  void swapBuffers();
  void pollEvents();

  [[nodiscard]] int framebufferWidth() const;
  [[nodiscard]] int framebufferHeight() const;

  /// Non-owning. Valid while this Window is alive.
  [[nodiscard]] GLFWwindow* handle() const { return window_; }

private:
  GLFWwindow* window_ = nullptr;
};

}  // namespace mario::platform
