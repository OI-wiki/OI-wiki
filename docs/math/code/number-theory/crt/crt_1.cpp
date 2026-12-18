#include <cfloat>
#include <iostream>
#include <vector>
using namespace std;
using LL = long long;
using ULL = unsigned long long;

LL exgcd(LL a, LL b, LL& x, LL& y) {
  if (!b) {
    x = 1;
    y = 0;
    return a;
  }
  LL d = exgcd(b, a % b, y, x);
  y -= a / b * x;
  return d;
}

LL mul(LL a, LL b, LL m) {
  LL c = (ULL)a * b - (ULL)((long double)a / m * b + 0.5L) * m;
  return c < 0 ? c + m : c;
}

// --8<-- [start:core]
LL CRT(int k, LL* a, LL* r) {
  LL n = 1;
  unsigned long long ans = 0;
  for (int i = 1; i <= k; i++) n = n * r[i];
  for (int i = 1; i <= k; i++) {
    LL m = n / r[i], b, y;
    exgcd(m, r[i], b, y);  // b * m mod r[i] = 1
    if (b < 0) b += r[i];
    LL ai = a[i] % r[i];
    if (ai < 0) ai += r[i];
    ans = (ans + mul(ai * m, b, n)) % n;
  }
  return ans;
}

// --8<-- [end:core]
int main() {
  int k;
  cin >> k;
  vector<LL> a(k + 1), r(k + 1);
  for (int i = 1; i <= k; ++i) cin >> r[i] >> a[i];
  cout << CRT(k, a.data(), r.data()) << "\n";
}
