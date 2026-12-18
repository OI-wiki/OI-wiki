#include <cmath>
#include <iostream>
#include <utility>
#include <vector>
using namespace std;
constexpr double eps = 1e-7;

struct matrix {
  int n;
  vector<vector<double>> mat;

  explicit matrix(int n) : n(n), mat(n, vector<double>(n)) {}

  void print() {
    cout << "MATRIX " << n << " " << n << endl;
    for (int i = 0; i < n; i++) {
      for (int j = 0; j < n; j++) {
        if (j) cout << ' ';
        cout << mat[i][j];
      }
      cout << endl;
    }
  }

  double gauss() {
    double ans = 1;
    for (int i = 0; i < n; i++) {
      int sid = i;
      for (int j = i + 1; j < n; j++)
        if (abs(mat[j][i]) > abs(mat[sid][i])) sid = j;
      if (abs(mat[sid][i]) <= eps) return 0;
      if (sid != i) {
        for (int j = 0; j < n; j++) swap(mat[sid][j], mat[i][j]);
        ans = -ans;
      }
      for (int j = i + 1; j < n; j++) {
        double ratio = mat[j][i] / mat[i][i];
        mat[j][i] = 0;
        for (int k = i + 1; k < n; k++) {
          mat[j][k] -= mat[i][k] * ratio;
        }
      }
    }
    for (int i = 0; i < n; i++) ans *= mat[i][i];
    return ans;
  }
};

int main() {
  int n, m;
  cin >> n >> m;
  matrix T(n);
  while (m--) {
    int u, v;
    cin >> u >> v;
    --u, --v;
    ++T.mat[u][u];
    ++T.mat[v][v];
    --T.mat[u][v];
    --T.mat[v][u];
  }
  --T.n;  // 删去 Laplace 矩阵的最后一行和最后一列
  T.print();
  double ans = T.gauss();
  T.print();
  cout << ans << endl;
}
