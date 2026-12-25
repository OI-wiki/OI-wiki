import sys


# --8<-- [start:core]
def pre(n):
    pri = []
    not_prime = [False] * (n + 2)
    mu = [0] * (n + 2)
    mu[1] = 1
    for i in range(2, n + 1):
        if not not_prime[i]:
            pri.append(i)
            mu[i] = -1
        for pri_j in pri:
            if i * pri_j > n:
                break
            not_prime[i * pri_j] = True
            if i % pri_j == 0:
                mu[i * pri_j] = 0
                break
            mu[i * pri_j] = -mu[i]
    return mu


# --8<-- [end:core]

for n in map(int, sys.stdin.buffer.read().split()):
    mu = pre(n)
    print(mu[n])
