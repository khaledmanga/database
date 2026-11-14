#include <iostream>
#include <string>

int main() {
  std::string command;
  std::cout << "database> " << std::flush;
  while (std::getline(std::cin, command)) {
    std::cout << "database> " << std::flush;
  }

  return 0;
}
