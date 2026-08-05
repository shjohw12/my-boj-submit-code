import sys

n = int(sys.stdin.readline())

a = sys.stdin.readlines()

for i in a:
    res = 0
    cur = 0
    i = i.rstrip()
    for j in i:
        if j == "X":
            cur = 0
        else:
            cur += 1
            res += cur
    print(res)
