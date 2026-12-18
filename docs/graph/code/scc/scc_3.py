# Sample provenance: https://www.luogu.com.cn/problem/P2341 (same Popular Cows exercise linked in the article); additional disconnected/singleton cases.
import sys
from types import SimpleNamespace

sys.setrecursionlimit(1000000)
n, m = map(int, input().split())
head = [0] * (n + 1)
e = [None]
edges = []
for _ in range(m):
    u, v = map(int, input().split())
    edges.append((u, v))
    e.append(SimpleNamespace(to=v, next=head[u]))
    head[u] = len(e) - 1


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
stack1 = [0] * N
stack2 = [0] * N


def gabow(u):
    global p1, p2, dfs_clock, scc_cnt
    p1 += 1
    p2 += 1
    stack1[p1] = u
    stack2[p2] = u
    dfs_clock += 1
    low[u] = dfs_clock
    i = head[u]
    while i:
        v = e[i].to
        if not low[v]:
            gabow(v)
        elif not sccno[v]:
            while low[stack2[p2]] > low[v]:
                p2 -= 1
        i = e[i].next
    if stack2[p2] == u:
        p2 -= 1
        scc_cnt += 1
        while stack1[p1] != u:
            x = stack1[p1]
            sccno[x] = scc_cnt
            p1 -= 1
        sccno[u] = scc_cnt
        p1 -= 1


def find_scc(n):
    global dfs_clock, scc_cnt, p1, p2, sccno, low
    dfs_clock = scc_cnt = 0
    p1 = p2 = 0
    sccno = [0] * N
    low = [0] * N
    for i in range(1, n + 1):
        if not low[i]:
            gabow(i)


# --8<-- [end:core]

find_scc(n)
answer(sccno, scc_cnt)
