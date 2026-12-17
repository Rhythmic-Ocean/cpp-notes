
#include <exception>
#include <memory>
#include <mutex>
#include <stack>
class empty_stack : std::exception {
  const char *what() const noexcept { return "Empty Stack\n"; }
};

template <typename T> class threadsafe_stack {
private:
  std::stack<T> data;
  // mean even when u call a const member function where the instace itself
  // would be const, this internal data member is always mutable
  mutable std::mutex m;

public:
  threadsafe_stack() {}
  // We don't intitialze our data with member initializer, instead we do it
  // inside constructor body to do the mutex locking first so that other thread
  // are not gonna operate on other while we are copying stuffs from it.

  //*this is brand new so don't need to lock it as there is no way it can be
  // used anywhere else

  threadsafe_stack(const threadsafe_stack &other) {
    std::lock_guard<std::mutex> lock(other.m);
    data = other.data;
  }

  // deleted cause we have to lock two stacks simultaneously which can be
  // dangerous and cause deadlock
  threadsafe_stack &operator=(const threadsafe_stack &) = delete;

  // Move can work too, but if other.data suddently empties out while multiple
  // threads might be working on it, it's almost always a bug so not
  // recommended:
  // threadsafe_stack(threadsafe_stack &&other) {
  //   std::lock_guard<std::mutex> lock(other.m);
  //   data = std::move(other.data);
  // }
  // So we delete it!
  threadsafe_stack(const threadsafe_stack &&other) = delete;

  // Deleting move assignment for the same reason as for move constructor
  threadsafe_stack &operator=(const threadsafe_stack &&) = delete;

  void push(T new_value) {
    std::lock_guard<std::mutex> lock(m);
    data.push(new_value);
  }

  // Option 3 returning a shared pointer
  std::shared_ptr<T> pop() {
    std::lock_guard<std::mutex> lock(m);
    if (data.empty())
      throw empty_stack();
    std::shared_ptr<T> const res(std::make_shared<T>(data.top()));
    data.pop();
    return res;
  }

  // Option 1 user passing in a refernce and we copy the value into it
  void pop(T &val) {
    std::lock_guard<std::mutex> lock(m);
    if (data.empty())
      throw empty_stack();
    val = data.top();
    data.pop();
  }

  bool empty() const {
    std::lock_guard<std::mutex> lock(m);
    return data.empty();
  }
};
