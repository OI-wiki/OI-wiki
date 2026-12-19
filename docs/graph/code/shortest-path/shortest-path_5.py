# Sample provenance: https://www.luogu.com.cn/problem/P3371 and the same regression fixtures as the C++ version.
import sys

# --8<-- [start:core]
from collections import deque

INF = 0x3F3F3F3F3F3F3F3F


def spfa(e, s):
    global dis
    n = len(e) - 1  # 结点编号从 1 开始
    dis = [INF] * (n + 1)
    cnt = [0] * (n + 1)
    vis = [False] * (n + 1)
    q = deque()

    dis[s] = 0
    vis[s] = True
    q.append(s)
    while q:
        u = q.popleft()
        vis[u] = False
        for v, w in e[u]:
            if dis[v] > dis[u] + w:
                dis[v] = dis[u] + w
                cnt[v] = cnt[u] + 1  # 记录最短路经过的边数
                if cnt[v] >= n:
                    return False
                # 在不经过负环的情况下，最短路至多经过 n - 1 条边
                # 因此如果经过了多于 n 条边，一定说明经过了负环
                if not vis[v]:
                    q.append(v)
                    vis[v] = True
    return True


# --8<-- [end:core]

data = map(int, sys.stdin.buffer.read().split())
n, m, source = next(data), next(data), next(data)
e = [[] for _ in range(n + 1)]
for _ in range(m):
    u, v, w = next(data), next(data), next(data)
    e[u].append((v, w))
if not spfa(e, source):
    print("NEGATIVE CYCLE")
else:
    print(*(dis[u] if dis[u] != INF else 2147483647 for u in range(1, n + 1)))
