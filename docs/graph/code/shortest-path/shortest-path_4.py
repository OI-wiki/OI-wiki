# Sample provenance: https://www.luogu.com.cn/problem/P3371 and the same regression fixtures as the C++ version.
import sys

# --8<-- [start:core]
INF = 0x3F3F3F3F3F3F3F3F
edges = []  # 每条边用三元组 (u, v, w) 表示


def bellmanford(n, s):
    global dis
    dis = [INF] * (n + 1)
    dis[s] = 0
    for i in range(1, n + 1):
        flag = False
        for u, v, w in edges:
            # 跳过不可达的起点，避免将负边权加到 INF 上
            if dis[u] == INF:
                continue
            if dis[v] > dis[u] + w:
                dis[v] = dis[u] + w
                flag = True
        # 没有可以松弛的边时就停止算法
        if not flag:
            break
    # 第 n 轮循环仍然可以松弛时说明 s 点可以抵达一个负环
    return flag


# --8<-- [end:core]

data = map(int, sys.stdin.buffer.read().split())
n, m, source = next(data), next(data), next(data)
for _ in range(m):
    edges.append((next(data), next(data), next(data)))
if bellmanford(n, source):
    print("NEGATIVE CYCLE")
else:
    print(*(dis[u] if dis[u] != INF else 2147483647 for u in range(1, n + 1)))
