#include <deque>
#include <iostream>
#include <queue>

namespace declaration_example {
// --8<-- [start:example135]
// clang-format off
template<
    class T,
    class Container = std::deque<T>
> class queue;
// --8<-- [end:example135]
// clang-format on
}  // namespace declaration_example

int main() {
  std::queue<int> container;
  int x;
  while (std::cin >> x) container.push(x);
  while (!container.empty()) {
    std::cout << container.front() << '\n';
    container.pop();
  }
}
