#include <iostream>

int main(int argc, char *argv[]) {
  int n;
  std::cout << "Hello World\nGive a num: ";
  std::cin >> n;
  std::cout << "\n" << n << "\n";
  for (int i = 1; i < argc; i++) {
    std::cout << argv[i] << "\n";
  }
  return 0;
}
