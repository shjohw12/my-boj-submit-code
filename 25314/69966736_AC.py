import sys
input = lambda: sys.stdin.readline().strip('\n')

n = int(input())

for i in range(n//4):
	print("long ",end="")

print("int")