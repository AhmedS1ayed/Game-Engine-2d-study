#include "mario/app/fixed_timestep.hpp"

#include <algorithm>
#include <cmath>

namespace mario::app {

int FixedTimestep::advance(double frame_dt) {
  if (!std::isfinite(frame_dt) || frame_dt < 0.0) {
    frame_dt = 0.0;
  }
  frame_dt = std::min(frame_dt, max_frame_dt);
  accumulator += frame_dt;

  int steps = 0;
  while (accumulator >= fixed_dt) {
    accumulator -= fixed_dt;
    ++steps;
  }
  return steps;
}

double FixedTimestep::alpha() const {
  if (fixed_dt <= 0.0) {
    return 0.0;
  }
  return accumulator / fixed_dt;
}

}  // namespace mario::app
