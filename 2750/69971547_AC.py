import sys
input = lambda: sys.stdin.readline().strip('\n')

n = int(input())

arr = [0 for i in range(n)]

for i in range(n):
	a = int(input())
	arr[i] = a

arr.sort()

for i in range(n):
	print(arr[i])