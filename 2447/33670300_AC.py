import sys

a = [[" " for y in range(3 ** 7)] for x in range(3 ** 7)]

n = int(sys.stdin.readline())


def solve(x1, x2, y1, y2):
    if x2 - x1 + 1 == 3:
        for x in range(x1, x2 + 1):
            for y in range(y1, y2 + 1):
                a[x][y] = "*"
        a[x1 + 1][y1 + 1] = " "
        return

    d = (x2 - x1 + 1) // 3

    for x in range(3):
        for y in range(3):
            if x == 1 and y == 1:
                continue
            solve(x1 + x * d, x1 + (x + 1) * d - 1, y1 + y * d, y1 + (y + 1) * d - 1)


solve(0, n - 1, 0, n - 1)

for i in range(n):
    for j in range(n):
        sys.stdout.write(a[i][j])
    sys.stdout.write("\n")
