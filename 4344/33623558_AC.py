import sys

TC = int(sys.stdin.readline())

for tc in range(TC):
    t = list(map(int, sys.stdin.readline().split()))
    n = t[0]
    a = t[1:]
    avg = sum(a) / len(a)
    cnt = 0
    for i in a:
        cnt += i > avg
    print("{:.3f}%".format(cnt / n * 100))
