# Sample provenance: https://www.luogu.com.cn/problem/P3371 and the same regression fixtures as the C++ version.

import sys

# --8<-- [start:core]
from heapq import heappop, heappush

INF = 0x3F3F3F3F3F3F3F3F


def dijkstra(e, s):
    """给定邻接表 e 和起点 s，返回从 s 到各结点的最短路长度．"""
    dis = [INF] * len(e)
    vis = [False] * len(e)
    dis[s] = 0
    q = [(0, s)]
    while q:
        _, u = heappop(q)
        if vis[u]:
            continue
        vis[u] = True
        for v, w in e[u]:
            if dis[v] > dis[u] + w:
                dis[v] = dis[u] + w
                heappush(q, (dis[v], v))
    return dis


# --8<-- [end:core]

data = map(int, sys.stdin.buffer.read().split())
n, m, source = next(data), next(data), next(data)
e = [[] for _ in range(n + 1)]
for _ in range(m):
    u, v, w = next(data), next(data), next(data)
    e[u].append((v, w))
dis = dijkstra(e, source)
print(*(dis[u] if dis[u] != INF else 2147483647 for u in range(1, n + 1)))
