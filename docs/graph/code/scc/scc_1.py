# Sample provenance: https://www.luogu.com.cn/problem/P2341 (same Popular Cows exercise linked in the article); additional disconnected/singleton cases.
import sys
from types import SimpleNamespace

sys.setrecursionlimit(1000000)
n, m = map(int, input().split())
h = [0] * (n + 1)
e = [None]
edges = []
for _ in range(m):
    u, v = map(int, input().split())
    edges.append((u, v))
    e.append(SimpleNamespace(t=v, nex=h[u]))
    h[u] = len(e) - 1


def answer(component, count):
    sizes = [0] * (count + 1)
    outgoing = [False] * (count + 1)
    for u in range(1, n + 1):
        sizes[component[u]] += 1
    for u, v in edges:
        if component[u] != component[v]:
            outgoing[component[u]] = True
    sinks = [c for c in range(1, count + 1) if not outgoing[c]]
    print(sizes[sinks[0]] if len(sinks) == 1 else 0)


# --8<-- [start:core]
N = n + 1
dfn = [0] * N
low = [0] * N
dfncnt = 0
s = [0] * N
in_stack = [False] * N
tp = 0
scc = [0] * N  # 结点 i 所在 SCC 的编号
sc = 0
sz = [0] * N  # 第 i 个 SCC 的大小


def tarjan(u):
    global dfncnt, tp, sc
    dfncnt += 1
    tp += 1
    low[u] = dfn[u] = dfncnt
    s[tp] = u
    in_stack[u] = True
    i = h[u]
    while i:
        v = e[i].t
        if not dfn[v]:
            tarjan(v)
            low[u] = min(low[u], low[v])
        elif in_stack[v]:
            low[u] = min(low[u], dfn[v])
        i = e[i].nex
    if dfn[u] == low[u]:
        sc += 1
        while s[tp] != u:
            x = s[tp]
            scc[x] = sc
            sz[sc] += 1
            in_stack[x] = False
            tp -= 1
        scc[u] = sc
        sz[sc] += 1
        in_stack[u] = False
        tp -= 1


# --8<-- [end:core]

for u in range(1, n + 1):
    if not dfn[u]:
        tarjan(u)
answer(scc, sc)
