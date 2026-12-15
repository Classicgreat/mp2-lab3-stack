#include "../include/calculator.h"
#include <iostream>
#include <string>

using namespace std;

int main() {
  Calculator<Container, LStack> c;
  std::string line;
  c.SetVar("x", 10);
  while (true) {
    std::cout << "Enter math str: ";
    if (!std::getline(std::cin, line) || line.empty())
      break;

    try {
      c.SetInfix(line);
      double res = c.Calc();
      std::cout << "Result: " << res << "\n";
    } catch (const std::string &e) {
      std::cerr << "Error: " << e << "\n";
    } catch (const char *e) {
      std::cerr << "Error: " << e << "\n";
    }
  }
}
