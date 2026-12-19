#include <iostream>
#include <tuple>
#include <utility>
#include <vector>

// Find the continued fraction representation of P/Q.
auto fraction(long long p, long long q) {
  std::vector<long long> a;
  while (q) {
    a.push_back(p / q);
    std::tie(p, q) = std::make_pair(q, p % q);
  }
  return a;
}

// Find the convergents of a continued fraction A.
// Numerators and denominators stored separately in P and Q.
auto convergents(std::vector<long long> a) {
  std::vector<long long> p = {0, 1};
  std::vector<long long> q = {1, 0};
  for (auto it : a) {
    p.push_back(p.back() * it + p.end()[-2]);
    q.push_back(q.back() * it + q.end()[-2]);
  }
  return std::make_pair(p, q);
}

// Find [ah, ph, qh] such that points r[i]=(ph[i], qh[i]) constitute
// upper convex hull of lattice points on 0 <= x <= N and 0 <= y <= r * x,
// where r = [a0, a1, a2, ...] and there are ah[i]-1 integer points on the
// segment between r[i] and r[i+1].
auto hull(std::vector<long long> a, long long N) {
  std::vector<long long> p, q;
  std::tie(p, q) = convergents(a);
  long long t = N / q.back();
  std::vector<long long> ah = {t};
  std::vector<long long> ph = {0, t * p.back()};
  std::vector<long long> qh = {0, t * q.back()};

  for (std::size_t i = q.size() - 1; i; --i) {
    if (i % 2) {
      while (qh.back() + q[i - 1] <= N) {
        t = (N - qh.back() - q[i - 1]) / q[i];
        long long dp = p[i - 1] + t * p[i];
        long long dq = q[i - 1] + t * q[i];
        long long k = (N - qh.back()) / dq;
        ah.push_back(k);
        ph.push_back(ph.back() + k * dp);
        qh.push_back(qh.back() + k * dq);
      }
    }
  }
  return std::make_tuple(ah, ph, qh);
}

// Find sum of floor(k * x) for k in [1, N] and x = [a0; a1, a2, ...]
long long sum_floor(std::vector<long long> a, long long N) {
  N++;
  std::vector<long long> ah, ph, qh;
  std::tie(ah, ph, qh) = hull(a, N);

  // The number of lattice points within a vertical right trapezoid
  // on points (0; 0) - (0; y1) - (dx; y2) - (dx; 0) that has
  // a+1 integer points on the segment (0; y1) - (dx; y2).
  auto picks = [](long long y1, long long y2, long long dx, long long a) {
    long long b = y1 + y2 + a + dx;
    long long A = (y1 + y2) * dx;
    return (A + b) / 2 - y2;  // = (A - b + 2) // 2 + b - (y2 + 1)
  };

  long long ans = 0;
  for (std::size_t i = 1; i < qh.size(); i++) {
    ans += picks(ph[i - 1], ph[i], qh[i] - qh[i - 1], ah[i - 1]);
  }
  return ans - N;
}

// --8<-- [start:core]
long long solve(long long p, long long q, long long n) {
  p %= q;
  long long t = n * (n + 1) / 2;
  long long s = sum_floor(fraction(p, q), n);
  // 将 t 拆成 q 的倍数和余数，先抵消整倍数，避免 p * t 溢出．
  return p * (t % q) - q * (s - p * (t / q));
}

// --8<-- [end:core]
int main() {
  int t;
  std::cin >> t;
  for (; t; --t) {
    long long p, q, n;
    std::cin >> p >> q >> n;
    std::cout << solve(p, q, n) << '\n';
  }
  return 0;
}
