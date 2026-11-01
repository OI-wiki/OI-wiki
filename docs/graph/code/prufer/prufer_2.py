# Sample provenance: https://www.luogu.com.cn/problem/P6086 and two-vertex boundary cases.
import sys


# --8<-- [start:core]
from array import array


def count_occurrences(values, n):
    count = array("I", [0]) * (n + 1)
    for v in values:
        count[v] += 1
    return count


def pruefer_code(parent):
    # 结点编号为 1 到 n，根为 n，parent[u - 1] 是 u 的父结点。
    n = len(parent) + 1
    children = count_occurrences(parent, n)
    ptr = 1
    while children[ptr]:
        ptr += 1
    leaf = ptr
    for _ in range(n - 2):
        v = parent[leaf - 1]
        yield v
        children[v] -= 1
        if children[v] == 0 and v < ptr:
            leaf = v
        else:
            ptr += 1
            while children[ptr]:
                ptr += 1
            leaf = ptr


# --8<-- [end:core]


def parent_checksum(code, n):
    remaining = count_occurrences(code, n)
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
    # 最后一个叶结点的父结点为根 n。
    return answer ^ (leaf * n)


def read_sequence(stream):
    values = array("I")
    tail = b""
    while chunk := stream.read(1 << 16):
        tokens = (tail + chunk).split()
        # 分块处可能截断一个整数，留到下一块再解析。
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
        answer = 0
        for i, v in enumerate(pruefer_code(values), 1):
            answer ^= i * v
    else:
        answer = parent_checksum(values, n)
    print(answer)


if __name__ == "__main__":
    main()
