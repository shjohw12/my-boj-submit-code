import sys


n = int(sys.stdin.readline())

a = sys.stdin.readline().rstrip()

res = 0

for i in a:
    res += int(i) - int("0")

print(res)
