# Sample provenance: https://www.luogu.com.cn/problem/P6086 and two-vertex boundary cases.
import sys
from array import array

# --8<-- [start:core]
# 同样以 0 为起点
adj = [[]]
parent = []


def dfs(v):
    for u in adj[v]:
        if u != parent[v]:
            parent[u] = v
            dfs(u)


def pruefer_code():
    n = len(adj)
    parent[:] = [0] * n
    parent[n - 1] = -1
    dfs(n - 1)

    ptr = -1
    degree = [0] * n
    for i in range(0, n):
        degree[i] = len(adj[i])
        if degree[i] == 1 and ptr == -1:
            ptr = i

    code = [0] * (n - 2)
    leaf = ptr
    for i in range(0, n - 2):
        next = parent[leaf]
        code[i] = next
        degree[next] -= 1
        if degree[next] == 1 and next < ptr:
            leaf = next
        else:
            ptr = ptr + 1
            while degree[ptr] != 1:
                ptr = ptr + 1
            leaf = ptr
    return code


# --8<-- [end:core]


def parent_checksum(code, n):
    remaining = array("I", [0]) * (n + 1)
    for v in code:
        remaining[v] += 1
    ptr = 1
    while remaining[ptr]:
        ptr += 1
    leaf = ptr
    answer = 0
    for v in code:
        answer ^= leaf * v
        remaining[v] -= 1
        if remaining[v] == 0 and v < ptr:
            leaf = v
        else:
            ptr += 1
            while remaining[ptr]:
                ptr += 1
            leaf = ptr
    # 最后一个叶结点的父结点为根 n．
    return answer ^ (leaf * n)


def read_sequence(stream):
    values = array("I")
    tail = b""
    while chunk := stream.read(1 << 16):
        tokens = (tail + chunk).split()
        # 分块处可能截断一个整数，留到下一块再解析．
        tail = b"" if chunk[-1:].isspace() else tokens.pop()
        values.extend(map(int, tokens))
    if tail:
        values.append(int(tail))
    return values


def main():
    stream = sys.stdin.buffer
    n, mode = map(int, stream.readline().split())
    values = read_sequence(stream)
    if mode == 1:
        sys.setrecursionlimit(max(sys.getrecursionlimit(), n + 10))
        # P6086 给出以 n 为根的父结点表，转成从 0 开始编号的邻接表．
        adj[:] = [[] for _ in range(n)]
        for u, p in enumerate(values):
            v = p - 1
            adj[u].append(v)
            adj[v].append(u)
        answer = 0
        for i, v in enumerate(pruefer_code(), 1):
            answer ^= i * (v + 1)
    else:
        answer = parent_checksum(values, n)
    print(answer)


if __name__ == "__main__":
    main()
