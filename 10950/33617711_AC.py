import sys


TC = int(sys.stdin.readline())

while TC:
    a, b = map(int, sys.stdin.readline().split())
    print(a + b)
    TC -= 1
