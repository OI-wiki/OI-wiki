// Sample source: https://www.luogu.com.cn/problem/P3379
#include <algorithm>
#include <iostream>
#include <utility>
#include <vector>
constexpr int N = 500005;
int head[N], count_edges;

struct Edge {
  int to, next;
} side[N << 1];

void add(int u, int v) {
  side[++count_edges] = Edge{v, head[u]};
  head[u] = count_edges;
}

// --8<-- [start:core]
int E[N << 1], pos[N], tot, lg[N << 1];
std::vector<int> st[20];  // n <= 500000，欧拉序列长度小于 2^20

void dfs(int u) {
  E[++tot] = u;
  pos[u] = tot;
  for (int i = head[u]; i; i = side[i].next) {
    int v = side[i].to;
    if (pos[v]) continue;
    dfs(v);
    E[++tot] = u;  // 从子结点回溯时再次记录 u
  }
}

void init() {
  for (int i = 2; i <= tot; ++i) lg[i] = lg[i >> 1] + 1;
  // ST 表维护区间内各结点首次出现位置的最小值．
  st[0].resize(tot + 1);
  for (int i = 1; i <= tot; ++i) st[0][i] = pos[E[i]];
  for (int i = 1; i <= lg[tot]; ++i) {
    int half = 1 << (i - 1);
    int last = tot - (1 << i) + 1;  // 长度为 2^i 的区间的最右起点
    st[i].resize(last + 1);
    for (int j = 1; j <= last; ++j) {
      st[i][j] = std::min(st[i - 1][j], st[i - 1][j + half]);
    }
  }
}

int query(int l, int r) {
  int k = lg[r - l + 1];
  return E[std::min(st[k][l], st[k][r + 1 - (1 << k)])];
}

// --8<-- [end:core]

int main() {
  std::cin.tie(nullptr)->sync_with_stdio(false);
  int n, m, root;
  std::cin >> n >> m >> root;
  for (int i = 1; i < n; ++i) {
    int u, v;
    std::cin >> u >> v;
    add(u, v);
    add(v, u);
  }
  dfs(root);
  init();
  while (m--) {
    int u, v;
    std::cin >> u >> v;
    int left = pos[u], right = pos[v];
    if (left > right) std::swap(left, right);
    std::cout << query(left, right) << '\n';
  }
}
