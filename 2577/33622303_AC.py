import sys

A = [0 for i in range(10)]

a = int(sys.stdin.readline())
b = int(sys.stdin.readline())
c = int(sys.stdin.readline())

a *= b * c

for i in str(a):
    A[int(i) - int("0")] += 1

for i in range(10):
    print(A[i])
