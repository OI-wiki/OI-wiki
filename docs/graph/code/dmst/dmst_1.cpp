#include <cstring>
#include <iomanip>
#include <iostream>
#include <vector>

using namespace std;

constexpr int N = 105;

struct Edge {
  int s, t;
  double w;
};

vector<Edge> e;
int n, m, pre[N], id[N], vis[N];
double ans, in[N];

// --8<-- [start:core]
int root;  // 根结点的编号，从 0 开始，缩环时更新

bool solve() {
  ans = 0;
  int u, v;
  for (;;) {
    for (int i = 0; i < n; ++i) in[i] = 1e100;
    for (int i = 0; i < m; ++i) {
      u = e[i].s;
      v = e[i].t;
      if (u != v && e[i].w < in[v]) {
        in[v] = e[i].w;
        pre[v] = u;
      }
    }
    for (int i = 0; i < n; ++i) {
      if (i != root && in[i] > 1e50) return false;
    }
    int tn = 0;
    memset(id, -1, sizeof id);
    memset(vis, -1, sizeof vis);
    in[root] = 0;
    for (int i = 0; i < n; ++i) {
      ans += in[i];
      v = i;
      while (vis[v] != i && id[v] == -1 && v != root) {
        vis[v] = i;
        v = pre[v];
      }
      if (v != root && id[v] == -1) {
        for (int u = pre[v]; u != v; u = pre[u]) id[u] = tn;
        id[v] = tn++;
      }
    }
    if (tn == 0) break;
    for (int i = 0; i < n; ++i) {
      if (id[i] == -1) id[i] = tn++;
    }
    for (int i = 0; i < m; ++i) {
      u = e[i].s;
      v = e[i].t;
      e[i].s = id[u];
      e[i].t = id[v];
      if (e[i].s != e[i].t) e[i].w -= in[v];
    }
    n = tn;
    root = id[root];
  }
  return true;
}

// --8<-- [end:core]

int main() {
  cin >> n >> m >> root;
  --root;
  for (int i = 0; i < m; ++i) {
    int u, v;
    double w;
    cin >> u >> v >> w;
    e.push_back({u - 1, v - 1, w});
  }
  if (solve())
    cout << fixed << setprecision(0) << ans << "\n";
  else
    cout << -1 << "\n";
}
