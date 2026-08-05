import sys

n = int(sys.stdin.readline())

a = list(map(int, sys.stdin.readline().split()))

mx = max(a)

res = 0.0

for i in a:
    res += i / mx * 100

res /= n

print("{:.10f}".format(res))
