#include <iostream>
#include <vector>
using namespace std;

// --8<-- [start:core]
vector<int> pre(int n) {
  vector<int> pri;
  vector<bool> not_prime(n + 2);
  vector<int> d(n + 2), num(n + 2);
  d[1] = 1;
  for (int i = 2; i <= n; ++i) {
    if (!not_prime[i]) {
      pri.push_back(i);
      d[i] = 2;
      num[i] = 1;
    }
    for (int pri_j : pri) {
      if (pri_j > n / i) break;
      not_prime[i * pri_j] = true;
      if (i % pri_j == 0) {
        num[i * pri_j] = num[i] + 1;
        d[i * pri_j] = d[i] / num[i * pri_j] * (num[i * pri_j] + 1);
        break;
      }
      num[i * pri_j] = 1;
      d[i * pri_j] = d[i] * 2;
    }
  }
  return d;
}

// --8<-- [end:core]
int main() {
  int n;
  while (cin >> n) {
    auto d = pre(n);
    cout << d[n] << "\n";
  }
}
