#include <iostream>
#include <thread>

void my_thread() { std::cout << "Thread 1" << std::endl; }

int main() {
  std::thread this_thread{my_thread};
  this_thread.join();
}
