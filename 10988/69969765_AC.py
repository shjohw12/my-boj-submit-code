import sys
input = lambda: sys.stdin.readline().strip('\n')

s = input()

print(1 if s == s[::-1] else 0)