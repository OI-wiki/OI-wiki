import sys


# --8<-- [start:core]
def pre(n):
    pri = []
    not_prime = [False] * (n + 2)
    d = [0] * (n + 2)
    num = [0] * (n + 2)
    d[1] = 1
    for i in range(2, n + 1):
        if not not_prime[i]:
            pri.append(i)
            d[i] = 2
            num[i] = 1
        for pri_j in pri:
            if i * pri_j > n:
                break
            not_prime[i * pri_j] = True
            if i % pri_j == 0:
                num[i * pri_j] = num[i] + 1
                d[i * pri_j] = d[i] // num[i * pri_j] * (num[i * pri_j] + 1)
                break
            num[i * pri_j] = 1
            d[i * pri_j] = d[i] * 2
    return d


# --8<-- [end:core]

for n in map(int, sys.stdin.buffer.read().split()):
    d = pre(n)
    print(d[n])
