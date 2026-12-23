// --8<-- [start:display]
#include <algorithm>
#include <iostream>
#include <vector>
using namespace std;

struct Edge {
  int to, nxt, val;

  Edge() {}

  Edge(int to, int nxt, int val) : to(to), nxt(nxt), val(val) {}
} e[300010];

int head[150010], cnt;

void addedge(int u, int v, int val) {
  e[++cnt] = Edge(v, head[u], val);
  head[u] = cnt;
}

int son[150010];  // 删去该点后，最大连通块的大小
bool vis[150010];

int getG(int now, int tot) {
  struct Frame {
    int u, fa, edge;  // 当前点、父结点、下一条待遍历的边
    int siz = 1, largest = 0;
  };

  vector<Frame> st{{now, 0, head[now]}};
  int root = now, maxp = tot;
  while (!st.empty()) {
    Frame& cur = st.back();
    if (cur.edge) {
      int i = cur.edge, v = e[i].to;
      cur.edge = e[i].nxt;
      if (v != cur.fa && !vis[v]) st.push_back({v, cur.u, head[v]});
      continue;
    }
    // 回溯时计入父结点一侧的连通块，再把子树大小传给父结点．
    int u = cur.u, siz = cur.siz;
    son[u] = max(cur.largest, tot - siz);
    if (son[u] < maxp) {
      maxp = son[u];
      root = u;
    }
    st.pop_back();
    if (!st.empty()) {
      st.back().siz += siz;
      st.back().largest = max(st.back().largest, siz);
    }
  }
  return root;
}

struct Node {
  int fa;
  vector<int> child;
} nd[150010];

int build(int now, int ntot) {
  int g = getG(now, ntot);
  vis[g] = true;
  for (int i = head[g]; i; i = e[i].nxt) {
    int vs = e[i].to;
    if (vis[vs]) continue;
    int tmp = build(vs, ntot - son[vs]);
    nd[tmp].fa = g;
    nd[g].child.push_back(tmp);
  }
  return g;
}

int virtroot;

int main() {
  int n;
  cin >> n;
  for (int i = 1; i < n; i++) {
    int u, v, val;
    cin >> u >> v >> val;
    addedge(u, v, val);
    addedge(v, u, val);
  }
  virtroot = build(1, n);
  // --8<-- [end:display]
  cout << virtroot << '\n';
  for (int u = 1; u <= n; ++u) cout << nd[u].fa << (u == n ? '\n' : ' ');
  // --8<-- [start:display_end]
}

// --8<-- [end:display_end]
