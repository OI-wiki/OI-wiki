#include <iostream>

// --8<-- [start:example69]
#include <cstdlib>

constexpr int N = 360007;  // 哈希表的槽位数

class Hash {
 private:
  int keys[N];
  int values[N] = {};
  bool used[N] = {};

 public:
  int& operator[](int n) noexcept {
    int idx = (n % N + N) % N;
    for (int cnt = 1; cnt <= N; ++cnt) {
      if (!used[idx]) {
        used[idx] = true;
        keys[idx] = n;
      }
      if (keys[idx] == n) return values[idx];
      idx = (idx + 1LL * cnt * cnt) % N;
    }
    std::exit(EXIT_FAILURE);
  }
};

// --8<-- [end:example69]

Hash table;

int main() {
  int q;
  std::cin >> q;
  while (q--) {
    int op, key, value;
    std::cin >> op >> key;
    if (op == 1) {
      std::cin >> value;
      table[key] = value;
    } else
      std::cout << table[key] << "\n";
  }
}
