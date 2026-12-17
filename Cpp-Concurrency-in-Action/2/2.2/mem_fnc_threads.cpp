
#include <thread>
class X {
public:
  void do_smthing();
};

int main() {
  X my_x;
  // can have a member function as thread initializer as long as the object is
  // passed as first arg
  std::thread my_thread{&X::do_smthing, &my_x};
}
