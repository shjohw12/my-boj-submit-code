import sys

a = [0 for _ in range(25)]

a[1] = 1

for i in range(2, 21):
    a[i] = a[i - 1] + a[i - 2]

n = int(sys.stdin.readline())

print(a[n])
