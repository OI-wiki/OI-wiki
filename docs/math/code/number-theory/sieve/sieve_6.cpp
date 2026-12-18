#include <iostream>
#include <vector>
using namespace std;

// --8<-- [start:core]
vector<int> pre(int n) {
  vector<int> pri;
  vector<bool> not_prime(n + 2);
  vector<int> mu(n + 2);
  mu[1] = 1;
  for (int i = 2; i <= n; ++i) {
    if (!not_prime[i]) {
      mu[i] = -1;
      pri.push_back(i);
    }
    for (int pri_j : pri) {
      if (pri_j > n / i) break;
      not_prime[i * pri_j] = true;
      if (i % pri_j == 0) {
        mu[i * pri_j] = 0;
        break;
      }
      mu[i * pri_j] = -mu[i];
    }
  }
  return mu;
}

// --8<-- [end:core]
int main() {
  int n;
  while (cin >> n) {
    auto mu = pre(n);
    cout << mu[n] << "\n";
  }
}
