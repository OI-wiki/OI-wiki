#include <algorithm>
#include <climits>
#include <cstdio>
using namespace std;

int main() {
  int n, x, y, a, b, minx = INT_MAX, maxx = INT_MIN, miny = INT_MAX,
                     maxy = INT_MIN;
  scanf("%d", &n);
  for (int i = 1; i <= n; i++) {
    scanf("%d%d", &a, &b);
    x = a + b, y = a - b;
    minx = min(minx, x), maxx = max(maxx, x);
    miny = min(miny, y), maxy = max(maxy, y);
  }
  printf("%d\n", max(maxx - minx, maxy - miny));
  return 0;
}
