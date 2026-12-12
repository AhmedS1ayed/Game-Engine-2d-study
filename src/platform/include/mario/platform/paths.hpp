#pragma once

#include <filesystem>

namespace mario::platform {

/// Locates the runtime `assets/` folder: next to the executable first, then the
/// working directory. Falls back to a relative `assets` path if neither exists.
std::filesystem::path findAssetRoot(const char* executable_path);

}  // namespace mario::platform
