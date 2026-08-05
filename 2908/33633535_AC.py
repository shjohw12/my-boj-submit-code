import sys

a, b = map(str, sys.stdin.readline().split())

a = "".join(reversed(a))
b = "".join(reversed(b))

if a > b:
    print(a)
else:
    print(b)
