import sys

sys.stdin.readline()

a = list(map(int, sys.stdin.readline().split()))

res = 0

for i in a:
    x = 2
    ok = True
    while x * x <= i:
        if i % x == 0:
            ok = False
            break
        x += 1
    if ok and i != 1:
        res += 1

print(res)
