
#include <functional>
#include <iostream>
void add(int a, int &b) { b += a; }

int main() {
  int a = 2;
  auto add_5 = std::bind(add, 5, std::placeholders::_1);
  // if passed without std::ref, a will be passed by value even tho add wants it
  // by reference
  add_5(std::ref(a));
  std::cout << a << std::endl;
  return 0;
}
