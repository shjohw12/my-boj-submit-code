import sys

n = int(sys.stdin.readline())

res = 0

for i in range(1, n + 1):
    x = i
    for j in str(i):
        x += int(j)
    if x == n:
        res = i
        break

print(res)
