// NOI 2018 屠龙勇士部分分代码（测试点 1～4、8～13）
#include <algorithm>
#include <iostream>
using namespace std;
long long n, m, a[100005], p[100005], aw[100005], atk[100005];

namespace one_game {
void solve() {
  // 恢复次数 y 增加 atk[1] 后，生命值对 atk[1] 的余数不变．
  for (int y = 0; y < atk[1]; ++y)
    if ((a[1] + p[1] * y) % atk[1] == 0) {
      cout << (a[1] + p[1] * y) / atk[1] << endl;
      return;
    }
  cout << -1 << endl;
}
}  // namespace one_game

namespace p_1 {
void solve() {
  long long k = atk[1], kt = 0;
  for (int i = 1; i <= n; ++i) {
    kt = max(kt, (a[i] + k - 1) / k);
    k = aw[i];
  }
  cout << kt << endl;
}
}  // namespace p_1

int main() {
  int T;
  cin >> T;
  while (T--) {
    cin >> n >> m;
    for (int i = 1; i <= n; i++) cin >> a[i];
    for (int i = 1; i <= n; i++) cin >> p[i];
    for (int i = 1; i <= n; i++) cin >> aw[i];
    for (int i = 1; i <= m; i++) cin >> atk[i];
    if (n == 1 && m == 1)
      one_game::solve();
    else if (m == 1 && *max_element(p + 1, p + n + 1) == 1)
      p_1::solve();
    else
      cout << -1 << endl;  // 其他情况未处理
  }
  return 0;
}
