# Sample provenance: https://www.luogu.com.cn/problem/P3371 and the same regression fixtures as the C++ version.

# --8<-- [start:core]
import heapq
from array import array
from sys import stdin

readline = stdin.buffer.readline
n, m, source = map(int, readline().split())


INF = (1 << 63) - 1
# 链式前向星：first[u] 是第一条出边，next_edge[i] 是下一条同起点的边
first = array("i", [-1]) * (n + 1)
next_edge = array("i", [0]) * m
targets = array("H" if n <= 65535 else "I", [0]) * m
weights = array("i", [0]) * m
for i in range(m):
    u, v, w = map(int, readline().split())
    targets[i], weights[i] = v, w
    next_edge[i], first[u] = first[u], i


def dijkstra(n, s):
    """
    输入：
    n: 顶点个数
    s:起点
    返回：
    dis:从s到每个顶点的最短路长度
    """
    stride = n + 1
    dis = [INF] * stride
    dis[s] = 0
    # 用一个整数保存 (距离, 点号)，其大小顺序与二元组相同
    q = [s]
    while q:
        distance, u = divmod(heapq.heappop(q), stride)
        if distance != dis[u]:
            continue
        i = first[u]
        while i != -1:
            v, w = targets[i], weights[i]
            i = next_edge[i]
            if dis[v] > distance + w:
                dis[v] = distance + w
                heapq.heappush(q, dis[v] * stride + v)
                # 定期清除过期条目，使堆的空间复杂度保持为 O(n)
                if len(q) > 2 * len(dis):
                    q = [key for key in q if key // stride == dis[key % stride]]
                    heapq.heapify(q)
    return dis


# --8<-- [end:core]

dis = dijkstra(n, source)
print(*(dis[u] if dis[u] != INF else 2147483647 for u in range(1, n + 1)))
