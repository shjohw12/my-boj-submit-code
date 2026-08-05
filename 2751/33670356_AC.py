from sys import stdin
from sys import stdout

n = int(stdin.readline())

a = [0 for i in range(n)]

for i in range(n):
    a[i] = int(stdin.readline())


a.sort()

for i in a:
    stdout.write("%d\n" % i)
