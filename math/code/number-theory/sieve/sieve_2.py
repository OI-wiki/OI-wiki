import sys

# --8<-- [start:core]
from math import isqrt


def Eratosthenes(n):
    prime = []
    is_prime = [True] * (n + 2)
    is_prime[0] = is_prime[1] = False
    # 让 i 循环到 <= sqrt(n)
    for i in range(2, isqrt(n) + 1):  # `isqrt` 是 Python 3.8 新增的函数
        if is_prime[i]:
            for j in range(i * i, n + 1, i):
                is_prime[j] = False
    for i in range(2, n + 1):
        if is_prime[i]:
            prime.append(i)
    return prime


# --8<-- [end:core]

data = list(map(int, sys.stdin.buffer.read().split()))
prime = Eratosthenes(data[0])
for k in data[2 : 2 + data[1]]:
    print(prime[k - 1])
