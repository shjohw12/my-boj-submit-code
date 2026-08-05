import sys

sys.stdin.readline()

lines = sys.stdin.readlines()

res = 0

for line in lines:
    a = [-1 for _ in range(26)]

    ok = True

    for i, j in enumerate(line.rstrip()):
        x = ord(j) - ord("a")
        if a[x] == -1 or a[x] == i - 1:
            a[x] = i
        else:
            ok = False
            break

    if ok:
        res += 1

print(res)
