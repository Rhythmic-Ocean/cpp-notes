#include <mutex>
class sm_obj {};
void swap(sm_obj &a, sm_obj &b);

class X {
private:
  sm_obj s{};
  std::mutex m;

public:
  X(sm_obj const &sd) : s{sd} {}

  friend void swap(X &a, X &b) {
    if (&a == &b)
      return;
    std::lock(a.m, b.m);
    std::lock_guard<std::mutex> lock_a(a.m, std::adopt_lock);
    std::lock_guard<std::mutex> lock_b(b.m, std::adopt_lock);
    swap(a.s, b.s);
  }
};
