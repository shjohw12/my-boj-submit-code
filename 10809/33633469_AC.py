import sys

a = [-1 for _ in range(26)]

s = sys.stdin.readline().rstrip()

for i, j in enumerate(s):
    x = ord(j) - ord("a")
    if a[x] == -1:
        a[x] = i

for i in range(26):
    print(a[i], end=" ")

print("")
