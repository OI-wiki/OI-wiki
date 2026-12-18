# Sample provenance: Same all-pairs shortest-path demonstration as the C++ implementation.
import sys

# --8<-- [start:inf]
INF = 1 << 60

# --8<-- [end:inf]

data = map(int, sys.stdin.buffer.read().split())
n, m = next(data), next(data)
f = [[INF] * (n + 1) for _ in range(n + 1)]
for u in range(1, n + 1):
    f[u][u] = 0
for _ in range(m):
    u, v, w = next(data), next(data), next(data)
    f[u][v] = min(f[u][v], w)

# --8<-- [start:core]
for k in range(1, n + 1):
    for x in range(1, n + 1):
        for y in range(1, n + 1):
            if f[x][k] != INF and f[k][y] != INF:
                f[x][y] = min(f[x][y], f[x][k] + f[k][y])
# --8<-- [end:core]

for row in f[1:]:
    print(*(value if value != INF else "INF" for value in row[1:]))
