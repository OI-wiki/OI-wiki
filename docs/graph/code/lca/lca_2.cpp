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
int E[N << 1], pos[N], tot;
int lg[N << 1], st[20][N << 1];  // n <= 500000，欧拉序列长度小于 2^20

void dfs(int root) {
  struct Frame {
    int u, edge;  // 当前结点和下一条待遍历的边
  };

  std::vector<Frame> path{{root, head[root]}};
  E[++tot] = root;
  pos[root] = tot;
  while (!path.empty()) {
    Frame& cur = path.back();
    if (!cur.edge) {
      path.pop_back();
      if (!path.empty()) E[++tot] = path.back().u;  // 回溯到父结点
      continue;
    }
    int i = cur.edge, v = side[i].to;
    cur.edge = side[i].next;
    if (pos[v]) continue;
    E[++tot] = v;
    pos[v] = tot;
    path.push_back({v, head[v]});
  }
}

void init() {
  for (int i = 2; i <= tot; ++i) lg[i] = lg[i >> 1] + 1;
  // ST 表维护区间内各结点首次出现位置的最小值．
  for (int i = 1; i <= tot; ++i) st[0][i] = pos[E[i]];
  for (int i = 1; i <= lg[tot]; ++i) {
    int half = 1 << (i - 1);
    for (int j = 1; j + (1 << i) - 1 <= tot; ++j) {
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
