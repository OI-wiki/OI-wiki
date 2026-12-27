#include <cmath>
#include <iomanip>
#include <iostream>
#include <random>

constexpr int N = 10005;
int n, x[N], y[N], w[N];
double ansx, ansy, dis;

std::mt19937 rng(0);  // 注意，在实际使用中，不应使用固定的随机种子．
std::uniform_real_distribution<double> unif_xy(-1.0, 1.0);
std::uniform_real_distribution<double> unif(0.0, 1.0);

double calc(double xx, double yy) {
  double res = 0;
  for (int i = 1; i <= n; ++i) {
    double dx = x[i] - xx, dy = y[i] - yy;
    res += sqrt(dx * dx + dy * dy) * w[i];
  }
  if (res < dis) dis = res, ansx = xx, ansy = yy;
  return res;
}

void simulateAnneal() {
  double t = 100000;
  double nowx = ansx, nowy = ansy;
  while (t > 0.001) {
    double nxtx = nowx + t * unif_xy(rng);
    double nxty = nowy + t * unif_xy(rng);
    double delta = calc(nxtx, nxty) - calc(nowx, nowy);
    if (exp(-delta / t) > unif(rng)) nowx = nxtx, nowy = nxty;
    t *= 0.97;
  }
  for (int i = 1; i <= 1000; ++i) {
    double nxtx = ansx + t * unif_xy(rng);
    double nxty = ansy + t * unif_xy(rng);
    calc(nxtx, nxty);
  }
}

int main() {
  std::cin.tie(nullptr)->sync_with_stdio(false);
  std::cin >> n;
  for (int i = 1; i <= n; ++i) {
    std::cin >> x[i] >> y[i] >> w[i];
    ansx += x[i], ansy += y[i];
  }
  ansx /= n, ansy /= n, dis = calc(ansx, ansy);
  simulateAnneal();
  std::cout << std::fixed << std::setprecision(3) << ansx << ' ' << ansy
            << '\n';
  return 0;
}
