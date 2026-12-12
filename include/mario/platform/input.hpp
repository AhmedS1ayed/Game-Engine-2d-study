#pragma once

namespace mario::platform {

/// Snapshot of keyboard state for one frame (filled by App; no GLFW in gameplay).
struct InputState {
  bool escape = false;
  // Expanded in later milestones (left/right/jump edges, gamepad, …).
};

class Window;

/// Poll platform input into a plain snapshot. Stub for scaffold.
InputState pollInput(const Window& window);

}  // namespace mario::platform
