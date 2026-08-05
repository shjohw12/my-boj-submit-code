import sys


def solve(n):
    d = 10
    prv = -1
    for i in str(n):
        if prv != -1:
            dd = int(i) - prv
            if d == 10:
                d = dd
            elif d != dd:
                return False
        prv = int(i)

    return True


n = int(sys.stdin.readline())

res = 0

for i in range(1, n + 1):
    if solve(i):
        res += 1

print(res)
