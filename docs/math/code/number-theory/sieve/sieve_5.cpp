#include <iostream>
#include <vector>
using namespace std;

// --8<-- [start:core]
vector<int> pre(int n) {
  vector<int> pri;
  vector<bool> not_prime(n + 2);
  vector<int> phi(n + 2);
  phi[1] = 1;
  for (int i = 2; i <= n; ++i) {
    if (!not_prime[i]) {
      pri.push_back(i);
      phi[i] = i - 1;
    }
    for (int pri_j : pri) {
      if (pri_j > n / i) break;
      not_prime[i * pri_j] = true;
      if (i % pri_j == 0) {
        phi[i * pri_j] = phi[i] * pri_j;
        break;
      }
      phi[i * pri_j] = phi[i] * phi[pri_j];
    }
  }
  return phi;
}

// --8<-- [end:core]
int main() {
  int n;
  while (cin >> n) {
    auto phi = pre(n);
    cout << phi[n] << "\n";
  }
}
