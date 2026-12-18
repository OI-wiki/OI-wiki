import sys


# --8<-- [start:core]
def Eratosthenes(n):
    prime = []
    is_prime = [True] * (n + 2)
    is_prime[0] = is_prime[1] = False
    for i in range(2, n + 1):
        if is_prime[i]:
            prime.append(i)
            if i * i > n:
                continue
            for j in range(i * i, n + 1, i):
                is_prime[j] = False
    return prime


# --8<-- [end:core]

data = list(map(int, sys.stdin.buffer.read().split()))
prime = Eratosthenes(data[0])
for k in data[2 : 2 + data[1]]:
    print(prime[k - 1])
