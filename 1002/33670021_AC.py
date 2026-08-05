import sys
import math

TC = int(sys.stdin.readline())


def square(x):
    return x * x


for tc in range(TC):
    x1, y1, r1, x2, y2, r2 = map(int, sys.stdin.readline().split())
    if (x1, y1, r1) == (x2, y2, r2):
        print(-1)
        continue
    d = math.sqrt(square(x1 - x2) + square(y1 - y2))

    if abs(r2 - r1) < d and d < r1 + r2:
        print(2)
    elif abs(r2 - r1) == d or d == r1 + r2:
        print(1)
    else:
        print(0)
