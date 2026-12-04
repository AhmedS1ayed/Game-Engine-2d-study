#include "mario/app/application.hpp"

#include <exception>
#include <iostream>

int main() {
  try {
    mario::app::Application app;
    return app.run();
  } catch (const std::exception& ex) {
    std::cerr << "Fatal: " << ex.what() << '\n';
    return 1;
  }
}
