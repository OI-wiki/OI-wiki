# Sample provenance: Same all-pairs shortest-path demonstration as the C++ implementation.
import sys

# --8<-- [start:inf]
INF = 1 << 60

# --8<-- [end:inf]

data = map(int, sys.stdin.buffer.read().split())
n, m = next(data), next(data)
f = [[[INF] * (n + 1) for _ in range(n + 1)] for _ in range(n + 1)]
for u in range(1, n + 1):
    f[0][u][u] = 0
for _ in range(m):
    u, v, w = next(data), next(data), next(data)
    f[0][u][v] = min(f[0][u][v], w)

# --8<-- [start:core]
for k in range(1, n + 1):
    for x in range(1, n + 1):
        for y in range(1, n + 1):
            f[k][x][y] = f[k - 1][x][y]
            if f[k - 1][x][k] != INF and f[k - 1][k][y] != INF:
                f[k][x][y] = min(f[k][x][y], f[k - 1][x][k] + f[k - 1][k][y])
# --8<-- [end:core]

for row in f[n][1:]:
    print(*(value if value != INF else "INF" for value in row[1:]))
