#include "mario/app/application.hpp"

#include <exception>
#include <iostream>

int main(int /*argc*/, char** argv) {
  try {
    mario::app::AppConfig config;
    config.executable_path = argv[0];
    mario::app::Application app(config);
    return app.run();
  } catch (const std::exception& ex) {
    std::cerr << "Fatal: " << ex.what() << '\n';
    return 1;
  }
}
