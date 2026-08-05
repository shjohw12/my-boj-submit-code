import sys

m = int(sys.stdin.readline())
n = int(sys.stdin.readline())

Sum = 0
mn = -1

for i in range(m, n + 1):
    if i == 1:
        continue
    x = 2
    ok = True
    while x * x <= i:
        if i % x == 0:
            ok = False
            break
        x += 1
    if ok:
        if mn == -1:
            mn = i
        Sum += i

if mn == -1:
    print(-1)
else:
    print(Sum)
    print(mn)
