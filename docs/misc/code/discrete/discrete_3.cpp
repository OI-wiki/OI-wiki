#include <algorithm>
#include <iostream>

constexpr int MAXN = 100005;
int arr[MAXN];

// --8<-- [start:data]
struct Data {
  int idx, val;

  bool operator<(const Data& o) const {
    if (val == o.val)
      return idx < o.idx;  // 当值相同时，先出现的元素离散化后的值更小
    return val < o.val;
  }
} tmp[MAXN];  // 也可以使用 std::pair

// --8<-- [end:data]

int main() {
  int n;
  std::cin >> n;
  for (int i = 1; i <= n; ++i) std::cin >> arr[i];
  // --8<-- [start:core]
  for (int i = 1; i <= n; ++i) tmp[i] = Data{i, arr[i]};
  std::sort(tmp + 1, tmp + n + 1);
  for (int i = 1; i <= n; ++i) arr[tmp[i].idx] = i;
  // --8<-- [end:core]
  for (int i = 1; i <= n; ++i) {
    if (i > 1) std::cout << ' ';
    std::cout << arr[i];
  }
  std::cout << '\n';
}
