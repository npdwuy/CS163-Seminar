class Fenwick:
    def __init__(self, n, a=None):
        self.n = n
        self.t = [0] * (n + 1)
        if a:
            for i in range(1, n + 1):
                self.t[i] += a[i - 1]
                nxt = i + (i & -i)
                if nxt <= n:
                    self.t[nxt] += self.t[i]

    def add(self, i, v):
        while i <= self.n:
            self.t[i] += v
            i += i & -i

    def get(self, i):
        s = 0
        while i > 0:
            s += self.t[i]
            i -= i & -i
        return s

    def query(self, l, r):
        return self.get(r) - self.get(l - 1) if l <= r else 0


if __name__ == "__main__":
    a = [3, 2, -1, 6, 5, 4, -3, 3, 7, 2, 3]
    n = len(a)
    bit = Fenwick(n, a)
    
    print(f"Sum[1..5]: {bit.query(1, 5)} | Expected: 15")
    
    bit.add(3, 5) # a[3] += 5
    print(f"Sum[1..5]: {bit.query(1, 5)} | Expected: 20")
    
    print(f"Sum[1..N]: {bit.query(1, n)}")