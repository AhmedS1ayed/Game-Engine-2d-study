#include "mario/platform/paths.hpp"

#include <system_error>

namespace mario::platform {

std::filesystem::path findAssetRoot(const char* executable_path) {
  namespace fs = std::filesystem;
  std::error_code ec;

  if (executable_path != nullptr && *executable_path != '\0') {
    const fs::path beside_exe = fs::path(executable_path).parent_path() / "assets";
    if (fs::is_directory(beside_exe, ec)) {
      return beside_exe;
    }
  }

  const fs::path in_cwd = fs::current_path(ec) / "assets";
  if (!ec && fs::is_directory(in_cwd, ec)) {
    return in_cwd;
  }

  return fs::path("assets");
}

}  // namespace mario::platform
