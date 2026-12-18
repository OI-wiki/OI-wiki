#include <iostream>
#include <queue>
#include <utility>

using namespace std;

constexpr int MAXN = 526010;
int V[MAXN], parent[MAXN], remaining[MAXN], rt[MAXN];

namespace trie {
constexpr int MAXH = 21;
constexpr int MAXNODE = MAXN * (MAXH + 2);  // 根结点和 MAXH + 1 层二进制位
int ch[MAXNODE][2], w[MAXNODE], xorv[MAXNODE];
int tot = 0;

int mknode() {
  ++tot;
  ch[tot][1] = ch[tot][0] = w[tot] = xorv[tot] = 0;
  return tot;
}

void maintain(int o) {
  w[o] = xorv[o] = 0;
  if (ch[o][0]) {
    w[o] += w[ch[o][0]];
    xorv[o] ^= xorv[ch[o][0]] << 1;
  }
  if (ch[o][1]) {
    w[o] += w[ch[o][1]];
    xorv[o] ^= (xorv[ch[o][1]] << 1) | (w[ch[o][1]] & 1);
  }
  w[o] = w[o] & 1;
}

void insert(int &o, int x, int dp) {
  if (!o) o = mknode();
  if (dp > MAXH) return (void)(w[o]++);
  insert(ch[o][x & 1], x >> 1, dp + 1);
  maintain(o);
}

int merge(int a, int b) {
  if (!a) return b;
  if (!b) return a;
  w[a] = w[a] + w[b];
  xorv[a] ^= xorv[b];
  ch[a][0] = merge(ch[a][0], ch[b][0]);
  ch[a][1] = merge(ch[a][1], ch[b][1]);
  return a;
}

void addall(int o) {
  if (!o || (!ch[o][0] && !ch[o][1])) return;
  swap(ch[o][0], ch[o][1]);
  if (ch[o][0]) addall(ch[o][0]);
  maintain(o);
}
}  // namespace trie

int main() {
  int n;
  cin >> n;
  for (int i = 1; i <= n; i++) cin >> V[i];
  for (int i = 2; i <= n; i++) {
    cin >> parent[i];
    ++remaining[parent[i]];
  }

  // 从叶子开始，等所有儿子的 trie 都合并后再处理父结点．
  queue<int> q;
  for (int i = 1; i <= n; ++i)
    if (remaining[i] == 0) q.push(i);

  long long ans = 0;
  while (!q.empty()) {
    int o = q.front();
    q.pop();
    trie::addall(rt[o]);
    trie::insert(rt[o], V[o], 0);
    ans += trie::xorv[rt[o]];

    if (o == 1) break;
    int p = parent[o];
    rt[p] = trie::merge(rt[p], rt[o]);
    if (--remaining[p] == 0) q.push(p);
  }
  cout << ans << '\n';
  return 0;
}
