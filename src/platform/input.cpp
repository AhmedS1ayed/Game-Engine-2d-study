#include "mario/platform/input.hpp"

#include "mario/platform/window.hpp"

#include <GLFW/glfw3.h>

namespace mario::platform {
namespace {

ButtonState makeButton(bool down, bool was_down) {
  ButtonState button;
  button.down = down;
  button.pressed = down && !was_down;
  button.released = !down && was_down;
  return button;
}

bool keyDown(GLFWwindow* handle, int key) {
  return glfwGetKey(handle, key) == GLFW_PRESS;
}

}  // namespace

InputState Input::sample(const Window& window) {
  GLFWwindow* handle = window.handle();

  const bool left_down =
      keyDown(handle, GLFW_KEY_A) || keyDown(handle, GLFW_KEY_LEFT);
  const bool right_down =
      keyDown(handle, GLFW_KEY_D) || keyDown(handle, GLFW_KEY_RIGHT);
  const bool jump_down =
      keyDown(handle, GLFW_KEY_SPACE) || keyDown(handle, GLFW_KEY_W) ||
      keyDown(handle, GLFW_KEY_UP);
  const bool escape_down = keyDown(handle, GLFW_KEY_ESCAPE);
  const bool start_down =
      keyDown(handle, GLFW_KEY_ENTER) || keyDown(handle, GLFW_KEY_KP_ENTER);

  InputState state;
  state.left = makeButton(left_down, left_was_down_);
  state.right = makeButton(right_down, right_was_down_);
  state.jump = makeButton(jump_down, jump_was_down_);
  state.escape = makeButton(escape_down, escape_was_down_);
  state.start = makeButton(start_down, start_was_down_);

  left_was_down_ = left_down;
  right_was_down_ = right_down;
  jump_was_down_ = jump_down;
  escape_was_down_ = escape_down;
  start_was_down_ = start_down;

  return state;
}

}  // namespace mario::platform
