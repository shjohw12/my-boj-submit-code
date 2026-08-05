import sys

TC = int(sys.stdin.readline())

for tc in range(TC):
    a, b = sys.stdin.readline().split()
    a = int(a)
    res = ""
    for i in b:
        res += i * a
    print(res)
