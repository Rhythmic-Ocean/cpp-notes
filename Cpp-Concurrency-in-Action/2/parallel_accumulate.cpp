#include <algorithm>
#include <functional>
#include <iterator>
#include <numeric>
#include <thread>
#include <vector>

template <typename Iterator, typename T> struct accumulate_block {
  void operator()(Iterator first, Iterator last, T &result) {
    result = std::accumulate(first, last, result);
  }
};

template <typename Iterator, typename T>
T accumulate_parallel(Iterator start, Iterator finish, T init) {
  const unsigned long len = std::distance(start, finish);
  if (!len)
    return init;

  const unsigned long min_items_per_thread{25};
  const unsigned long max_threads =
      (len + min_items_per_thread - 1 / min_items_per_thread);

  const unsigned long hardware_threads = std::thread::hardware_concurrency();
  const unsigned long num_threads =
      std::min(hardware_threads != 0 ? hardware_threads : 2, max_threads);

  const unsigned long block_size = len / num_threads;

  std::vector<T> intermediate_results(num_threads);
  // one less cuz we are also doing some work in main thread
  std::vector<std::thread> threads(num_threads - 1);

  Iterator block_start = start;
  for (int i{}; i < num_threads - 1; ++i) {
    Iterator block_end = block_start;
    std::advance(block_end, block_size);
    threads[i] = std::thread{accumulate_block<Iterator, T>(), block_start,
                             block_end, std::ref(intermediate_results[i])};
    block_start = block_end;
  }
  accumulate_block<Iterator, T>(block_start, finish,
                                intermediate_results[num_threads - 1]);
  std::for_each(threads.begin(), threads.end(),
                std::mem_fn(&std::thread::join));
  return std::accumulate(intermediate_results.begin(),
                         intermediate_results.end(), init);
}
