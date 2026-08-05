import sys

a = [[0, i + 1] for i in range(9)]

for i in range(9):
    a[i][0] = int(sys.stdin.readline())

print(max(a)[0], max(a)[1], sep="\n")
