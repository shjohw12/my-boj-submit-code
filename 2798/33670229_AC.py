import sys

# sys.stdin.readline().split()

n, m = map(int, sys.stdin.readline().split())

a = list(map(int, sys.stdin.readline().split()))

res = 0

for i in range(0, n):
    for j in range(i + 1, n):
        for k in range(j + 1, n):
            if a[i] + a[j] + a[k] <= m:
                res = max(res, a[i] + a[j] + a[k])


print(res)
