#include <cstdio>
#include <cstring>

constexpr int MAX_DEGREE = 1000;
double b[MAX_DEGREE + 1], c[MAX_DEGREE + 1];
constexpr double eps = 1e-10;

// --8<-- [start:core]
// a 是原始的多项式，n 是多项式次数，p 是待求的一次项，q 是待求的常数项
void Shie(double a[], int n, double* p, double* q) {
  // 数组 b 是多项式 a 除以当前迭代二次三项式的商
  memset(b, 0, sizeof(b));
  // 数组 c 是多项式 b 乘以 x 平方再除以当前迭代二次三项式的商
  memset(c, 0, sizeof(c));
  *p = 0;
  *q = 0;
  double dp = 1;
  double dq = 1;
  while (dp > eps || dp < -eps || dq > eps || dq < -eps)  // eps 自行设定
  {
    double p0 = *p;
    double q0 = *q;
    b[n - 2] = a[n];
    c[n - 2] = b[n - 2];
    b[n - 3] = a[n - 1] - p0 * b[n - 2];
    c[n - 3] = b[n - 3] - p0 * b[n - 2];
    int j;
    for (j = n - 4; j >= 0; j--) {
      b[j] = a[j + 2] - p0 * b[j + 1] - q0 * b[j + 2];
      c[j] = b[j] - p0 * c[j + 1] - q0 * c[j + 2];
    }
    double r = a[1] - p0 * b[0] - q0 * b[1];
    double s = a[0] - q0 * b[0];
    double rp = c[1];
    double sp = b[0] - q0 * c[2];
    double rq = c[0];
    double sq = -q0 * c[1];
    dp = (rp * s - r * sp) / (rp * sq - rq * sp);
    dq = (r * sq - rq * s) / (rp * sq - rq * sp);
    *p += dp;
    *q += dq;
  }
}

// --8<-- [end:core]

double a[MAX_DEGREE + 1];

int main(void) {
  int n;
  double p, q;
  if (scanf("%d", &n) != 1 || n < 3 || n > MAX_DEGREE) return 1;
  for (int i = 0; i <= n; ++i) {
    if (scanf("%lf", &a[i]) != 1) return 1;
  }
  Shie(a, n, &p, &q);
  printf("%.6f %.6f\n", p, q);
  return 0;
}
