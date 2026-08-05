import sys

# sys.stdin.readline().split()

res = []


def solve(n, x, y, z):
    if n == 1:
        res.append((x, y))
        return
    solve(n - 1, x, z, y)
    solve(1, x, y, z)
    solve(n - 1, z, y, x)


n = int(sys.stdin.readline())

solve(n, 1, 3, 2)

print(len(res))
for i in res:
    print(i[0], i[1], sep=" ")
