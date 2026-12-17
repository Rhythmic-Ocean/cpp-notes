// Returns size of a C type array during compile time
#include <cstddef>
template <typename T, std::size_t N>
constexpr std::size_t array_size(T (&)[N]) {
  return N;
}
