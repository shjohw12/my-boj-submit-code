import sys

a = [False for _ in range(10005)]


def solve(n):
    for i in str(n):
        n += int(i) - int("0")
    if n > 10000:
        return
    a[n] = True
    solve(n)


for i in range(1, 10001):
    solve(i)

for i in range(1, 10001):
    if a[i] == False:
        print(i)
