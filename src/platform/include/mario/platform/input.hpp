#pragma once

namespace mario::platform {

class Window;

/// Per-button snapshot: held state plus edges for this sample.
struct ButtonState {
  bool down = false;
  bool pressed = false;   // became down this sample
  bool released = false;  // became up this sample
};

/// Keyboard snapshot for one frame (no GLFW types — safe for gameplay).
struct InputState {
  ButtonState left;
  ButtonState right;
  ButtonState jump;
  ButtonState escape;
  ButtonState start;  // Enter: menus
};

/// Samples GLFW keys into InputState and tracks edges across frames.
class Input {
public:
  [[nodiscard]] InputState sample(const Window& window);

private:
  bool left_was_down_ = false;
  bool right_was_down_ = false;
  bool jump_was_down_ = false;
  bool escape_was_down_ = false;
  bool start_was_down_ = false;
};

}  // namespace mario::platform
