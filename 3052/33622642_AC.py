import sys

ma = {}

for i in range(10):
    n = int(sys.stdin.readline())
    n %= 42
    try:
        ma[n] += 1
    except KeyError:
        ma[n] = 1


print(len(ma))
