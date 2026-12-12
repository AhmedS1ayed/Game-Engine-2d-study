#pragma once

namespace mario::app {

/// Accumulates real frame time and yields fixed simulation steps.
struct FixedTimestep {
  double fixed_dt = 1.0 / 60.0;
  double max_frame_dt = 0.25;  // clamp to avoid spiral-of-death after stalls
  double accumulator = 0.0;

  /// Add clamped frame_dt; return how many fixed steps to run this frame.
  int advance(double frame_dt);

  /// Fraction of the next step already accumulated (0..1) for later interpolation.
  [[nodiscard]] double alpha() const;
};

}  // namespace mario::app
