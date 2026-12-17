#include <list>
#include <mutex>

// not thread-safe
std::list<int> sm_list;
std::mutex sm_mutex;

// When thread is in here, lock_guard construction auto locks the global mutex
// so any incoming thread can't lock add_to_list OR list_contains and is forced
// to sleep until the thread that's currently accessing them moves out

// lock_guard is better than lock(), unlock() pair cuz it prevents deadlock if
// you lock and return without unlock or simply forget

// Better way would be to have mutex and list as data members and the below two
// fncs as member functions and locking/unlocking mutexes whenever needed

// WARNING: If in above design u have a member function that returns
// pointer/reference of a protected data member, the class has lost control over
// it and can no longer gurenteed mutex safety
void add_to_list(int new_val) {
  std::lock_guard<std::mutex> guard(sm_mutex);
  sm_list.push_back(new_val);
}

bool list_contais(int val_to_find) {
  std::lock_guard<std::mutex> guard(sm_mutex);
  return std::ranges::find(sm_list, val_to_find) != sm_list.end();
}
