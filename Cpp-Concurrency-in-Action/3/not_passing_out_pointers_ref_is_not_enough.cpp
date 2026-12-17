/*
 * Just not passing pointers/references from member function is not enough. You
 * should also be careful not to pass it to external function calls you make
 * from within your class
 *
 * */

#include <mutex>
#include <string>
class some_data {
  int a;
  std::string b;

public:
  void do_something();
};

class data_wraper {
private:
  some_data data;
  std::mutex m;

public:
  template <typename Fnc> void process_data(Fnc fn) {
    std::lock_guard<std::mutex> l(m);
    // here we pass protected data to user supplied function!!
    // The function could only accept references and cause us race conditions
    fn(data);
  }
};
