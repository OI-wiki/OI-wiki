import sys


# --8<-- [start:core]
def pre(n):
    pri = []
    not_prime = [False] * (n + 2)
    f = [0] * (n + 2)
    g = [0] * (n + 2)
    g[1] = f[1] = 1
    for i in range(2, n + 1):
        if not not_prime[i]:
            pri.append(i)
            g[i] = i + 1
            f[i] = i + 1
        for pri_j in pri:
            if i * pri_j > n:
                break
            not_prime[i * pri_j] = True
            if i % pri_j == 0:
                g[i * pri_j] = g[i] * pri_j + 1
                f[i * pri_j] = f[i] // g[i] * g[i * pri_j]
                break
            f[i * pri_j] = f[i] * f[pri_j]
            g[i * pri_j] = 1 + pri_j
    return f


# --8<-- [end:core]

for n in map(int, sys.stdin.buffer.read().split()):
    f = pre(n)
    print(f[n])
