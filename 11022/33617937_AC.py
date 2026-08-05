import sys


TC = int(sys.stdin.readline())

for tc in range(TC):
    print("Case #{}: ".format(tc + 1), end="")
    a, b = map(int, sys.stdin.readline().split())
    print("{} + {} = {}".format(a, b, a + b))
