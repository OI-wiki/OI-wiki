# Sample provenance: https://www.luogu.com.cn/problem/P3371 and the same regression fixtures as the C++ version.
import sys

# --8<-- [start:core]
INF = 0x3F3F3F3F3F3F3F3F


def dijkstra(e, s):
    global dis
    n = len(e) - 1  # 结点编号从 1 开始
    dis = [INF] * (n + 1)
    vis = [False] * (n + 1)

    dis[s] = 0
    for i in range(1, n + 1):
        u = 0
        mind = INF
        for j in range(1, n + 1):
            if not vis[j] and dis[j] < mind:
                u = j
                mind = dis[j]
        if not u:
            break
        vis[u] = True
        for v, w in e[u]:
            dis[v] = min(dis[v], dis[u] + w)


# --8<-- [end:core]

data = map(int, sys.stdin.buffer.read().split())
n, m, source = next(data), next(data), next(data)
e = [[] for _ in range(n + 1)]
for _ in range(m):
    u, v, w = next(data), next(data), next(data)
    e[u].append((v, w))
dijkstra(e, source)
print(*(dis[u] if dis[u] != INF else 2147483647 for u in range(1, n + 1)))
