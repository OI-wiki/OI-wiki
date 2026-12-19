#include <algorithm>
#include <iostream>
#include <vector>

std::vector<int> num;
std::vector<std::vector<int>> tree, toleft;

// --8<-- [start:build]
// left、right 是区间左右端点，deep 是当前层数
void Build(int left, int right, int deep) {
  if (left == right) return;  // 到底层了
  int mid = (left + right) >> 1;
  // 从左儿子的容量中减去小于中位数的元素个数，
  // 剩下的 same 就是还需分到左儿子的中位数个数．
  int same = mid - left + 1;
  for (int i = left; i <= right; ++i)
    if (tree[deep][i] < num[mid]) --same;

  int ls = left;     // 分配到左儿子的第一个指针
  int rs = mid + 1;  // 分配到右儿子的第一个指针
  for (int i = left; i <= right; ++i) {
    int flag = 0;
    if (tree[deep][i] < num[mid] ||
        (tree[deep][i] == num[mid] && same > 0)) {  // 分配到左边的条件
      flag = 1;
      tree[deep + 1][ls] = tree[deep][i];
      ++ls;
      if (tree[deep][i] == num[mid]) --same;  // 平衡左右个数
    } else {
      tree[deep + 1][rs] = tree[deep][i];
      ++rs;
    }
    toleft[deep][i] = toleft[deep][i - 1] + flag;
  }
  Build(left, mid, deep + 1);
  Build(mid + 1, right, deep + 1);
}

// --8<-- [end:build]

// --8<-- [start:query]
int Query(int left, int right, int k, int l, int r, int deep) {
  if (left == right)
    return tree[deep][left];  // 写成 l == r 也无妨，因为目标区间也一定有答案
  int mid = (l + r) >> 1;
  // x、y 分别是 [l, left) 和 [l, right] 去左儿子的个数
  int x = toleft[deep][left - 1] - toleft[deep][l - 1];
  int y = toleft[deep][right] - toleft[deep][l - 1];
  // 去右儿子的元素从 mid + 1 开始，ry、rx 是查询右、左端点的偏移量
  int ry = right - l - y;
  int rx = left - l - x;
  int cnt = y - x;  // [left, right] 去左儿子的个数
  if (cnt >= k) {
    // 跳过前 x 个进入左儿子的元素，查询区间缩小为 [l + x, l + y - 1]．
    // 上图中，左儿子的序列为 [1, 3, 4, 2]．去掉原查询区间 [3, 7]
    // 之外的 1 和 2 后，只需查询左儿子的区间 [2, 3]．
    return Query(l + x, l + y - 1, k, l, mid, deep + 1);
  } else {
    // 在右儿子中查询时，要将 k 减去 cnt
    return Query(mid + rx + 1, mid + ry + 1, k - cnt, mid + 1, r, deep + 1);
  }
}

// --8<-- [end:query]

int main() {
  int n, q;
  std::cin >> n >> q;
  int levels = 1;
  for (int width = n - 1; width > 0; width >>= 1) ++levels;
  tree.assign(levels, std::vector<int>(n + 1));
  toleft.assign(levels, std::vector<int>(n + 1));
  for (int i = 1; i <= n; ++i) std::cin >> tree[0][i];
  num = tree[0];
  std::sort(num.begin() + 1, num.end());
  Build(1, n, 0);
  while (q--) {
    int left, right, k;
    std::cin >> left >> right >> k;
    std::cout << Query(left, right, k, 1, n, 0) << '\n';
  }
}
