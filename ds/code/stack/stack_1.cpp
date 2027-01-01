#include <iostream>
#include <string>

// --8<-- [start:example160]
constexpr int N = 100005;
// st[0] 表示栈中元素的数量，也是栈顶下标
int st[N] = {};

void push(int x) {
  if (st[0] < N - 1) st[++st[0]] = x;
}

// 取栈顶前应保证栈非空
int top() { return st[st[0]]; }

void pop() {
  if (st[0]) --st[0];
}

void clear() { st[0] = 0; }

// --8<-- [end:example160]

int main() {
  std::string op;
  while (std::cin >> op) {
    if (op == "push") {
      int x;
      std::cin >> x;
      push(x);
    } else if (op == "pop")
      pop();
    else if (op == "clear")
      clear();
    std::cout << st[0] << ' ';
    if (st[0])
      std::cout << top() << '\n';
    else
      std::cout << "empty\n";
  }
}
