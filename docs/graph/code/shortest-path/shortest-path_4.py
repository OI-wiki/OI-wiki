# Sample provenance: https://www.luogu.com.cn/problem/P3371 and the same regression fixtures as the C++ version.
# --8<-- [start:core]
from struct import Struct
from sys import stdin

readline = stdin.buffer.readline
n, m, source = map(int, readline().split())


INF = float("inf")
# 按点号范围选择宽度，边权使用有符号整数
edge = Struct("=HHi" if n <= 65535 else "=IIi")
edges = bytearray(m * edge.size)
for offset in range(0, len(edges), edge.size):
    u, v, w = map(int, readline().split())
    edge.pack_into(edges, offset, u, v, w)


def bellmanford(n, s):
    global dis
    dis = [INF] * (n + 1)
    dis[s] = 0
    for i in range(1, n + 1):
        flag = False
        for u, v, w in edge.iter_unpack(edges):
            if dis[u] == INF:
                continue
            # 无穷大与常数加减仍然为无穷大
            # 因此最短路长度为 INF 的点引出的边不可能发生松弛操作
            if dis[v] > dis[u] + w:
                dis[v] = dis[u] + w
                flag = True
        # 没有可以松弛的边时就停止算法
        if not flag:
            break
    # 第 n 轮循环仍然可以松弛时说明 s 点可以抵达一个负环
    return flag


# --8<-- [end:core]

negative = bellmanford(n, source)
if negative:
    print("NEGATIVE CYCLE")
else:
    print(*(dis[u] if dis[u] != INF else 2147483647 for u in range(1, n + 1)))
