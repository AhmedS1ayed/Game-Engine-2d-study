#pragma once

namespace mario::platform {

/// Monotonic clock helpers (seconds).
double nowSeconds();
double deltaSeconds(double previous_seconds);

}  // namespace mario::platform
