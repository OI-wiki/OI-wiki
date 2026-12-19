import sys


# --8<-- [start:core]
def pre(n):
    pri = []
    not_prime = [False] * (n + 2)
    phi = [0] * (n + 2)
    phi[1] = 1
    for i in range(2, n + 1):
        if not not_prime[i]:
            pri.append(i)
            phi[i] = i - 1
        for pri_j in pri:
            if i * pri_j > n:
                break
            not_prime[i * pri_j] = True
            if i % pri_j == 0:
                phi[i * pri_j] = phi[i] * pri_j
                break
            phi[i * pri_j] = phi[i] * phi[pri_j]
    return phi


# --8<-- [end:core]

for n in map(int, sys.stdin.buffer.read().split()):
    phi = pre(n)
    print(phi[n])
