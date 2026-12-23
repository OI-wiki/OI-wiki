#include <deque>
#include <iostream>
#include <memory>

namespace declaration_example {
// --8<-- [start:example137]
// clang-format off
template<
    class T,
    class Allocator = std::allocator<T>
> class deque;
// --8<-- [end:example137]
// clang-format on
}  // namespace declaration_example

int main() {
  std::deque<int> container;
  int a, b, c;
  std::cin >> a >> b >> c;
  container.push_back(a);
  container.push_front(b);
  container.push_back(c);
  std::cout << container.front() << ' ' << container.back() << '\n';
  container.pop_back();
  container.pop_front();
  std::cout << container.size() << ' ' << container.front() << '\n';
}
