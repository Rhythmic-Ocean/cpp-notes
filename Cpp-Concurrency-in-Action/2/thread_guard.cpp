/*
 * To make sure that the function that creates the thread WAITS for the thread
 *     before returning. i.e the thread object will join before getting
 *     destroyed
 * Only use if you wanna make your function wait for the thread to exit before
 * returning Protect against exceptions that might occur in thread creation
 * function
 * */

#include <thread>

class thread_guard {
  std::thread &t;

public:
  explicit thread_guard(std::thread &t_) : t(t_) {}
  ~thread_guard() {
    if (t.joinable()) {
      t.join();
    }
  }

  /*
  std::thread worker(do_work);
  thread_guard outer(worker);

  {
      thread_guard inner(outer);  // Hypothetical copy
  }  // inner's destructor joins worker here

  // outer is still alive, but worker has already been joined.

  To prevent something like above, would could be worse if thread somehow went
  out of scope when inner exits
  * */
  thread_guard(thread_guard const &) = delete;
  thread_guard &operator=(thread_guard const &) = delete;
};
