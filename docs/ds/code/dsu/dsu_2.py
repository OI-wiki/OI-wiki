class Dsu:
    def __init__(self, size):
        self.pa = list(range(size))

    # --8<-- [start:example33]
    def find(self, x):
        if self.pa[x] != x:
            self.pa[x] = self.find(self.pa[x])
        return self.pa[x]

    # --8<-- [end:example33]
    def unite(self, x, y):
        self.pa[self.find(x)] = self.find(y)


if __name__ == "__main__":
    n, m = map(int, input().split())
    d = Dsu(n + 1)
    for _ in range(m):
        z, x, y = map(int, input().split())
        if z == 1:
            d.unite(x, y)
        else:
            print("Y" if d.find(x) == d.find(y) else "N")
