# Sample provenance: https://www.luogu.com.cn/problem/P3371 and the same regression fixtures as the C++ version.
n, m, source = map(int, input().split())
# --8<-- [start:core]
from array import array
from collections import deque


neighbors = [array("i") for _ in range(n + 1)]
weights = [array("i") for _ in range(n + 1)]
INF = float("inf")


def spfa(n, s):
    global dis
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
        for v, w in zip(neighbors[u], weights[u]):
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

for _ in range(m):
    u, v, w = map(int, input().split())
    neighbors[u].append(v)
    weights[u].append(w)
negative = not spfa(n, source)
if negative:
    print("NEGATIVE CYCLE")
else:
    print(*(dis[u] if dis[u] != INF else 2147483647 for u in range(1, n + 1)))
