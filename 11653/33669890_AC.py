import sys

n = int(sys.stdin.readline())


x = 2

while x * x <= n:
    while n % x == 0:
        print(x)
        n //= x
    x += 1

if n > 1:
    print(n)
