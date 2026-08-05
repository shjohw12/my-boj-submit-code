import sys
input = lambda: sys.stdin.readline().strip('\n')

a,b,c = map(int, input().split())

if max(a,b,c) >= a+b+c-max(a,b,c):
	print(a+b+c-max(a,b,c) + a+b+c-max(a,b,c) - 1)
else:
	print(a+b+c)