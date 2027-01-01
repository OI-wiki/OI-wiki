#include <iostream>
#include <vector>
using namespace std;

// --8<-- [start:core]
vector<int> Eratosthenes(int n) {
  vector<int> prime;
  vector<bool> is_prime(n + 2, true);
  is_prime[0] = is_prime[1] = false;
  for (int i = 2; i <= n; ++i) {
    if (is_prime[i]) {
      prime.push_back(i);
      if (i > n / i) continue;
      // 小于 i * i 的 i 的倍数（除 i 本身外）都已被筛掉．
      for (int j = i * i; j <= n; j += i) is_prime[j] = false;
    }
  }
  return prime;
}

// --8<-- [end:core]
int main() {
  int n;
  cin >> n;
  auto prime = Eratosthenes(n);
  int q, k;
  cin >> q;
  while (q--) {
    cin >> k;
    cout << prime[k - 1] << "\n";
  }
}
