import sys


n = int(sys.stdin.readline())

a = 0
b = 0

if n < 10:
    b = n
else:
    a = n // 10
    b = n % 10

c, d = a, b

i = 1
while i:
    c, d = (d, (c + d) % 10)
    if (a, b) == (c, d):
        print(i)
        break
    i += 1
