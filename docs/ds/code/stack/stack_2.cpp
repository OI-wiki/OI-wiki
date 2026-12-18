#include <deque>
#include <iostream>
#include <stack>

namespace declaration_example {
// --8<-- [start:example162]
// clang-format off
template<
    class T,
    class Container = std::deque<T>
> class stack;
// --8<-- [end:example162]
// clang-format on
}  // namespace declaration_example

int main() {
  std::stack<int> container;
  int x;
  while (std::cin >> x) container.push(x);
  while (!container.empty()) {
    std::cout << container.top() << '\n';
    container.pop();
  }
}
