import sys
input = lambda: sys.stdin.readline().strip('\n')

arr = [[0 for j in range(100)] for i in range(100)]

n = int(input())

for t in range(n):
	a,b = map(int, input().split())
	for i in range(a, a+10):
		for j in range(b, b+10):
			arr[i][j] = 1

res=0

for i in range(100):
	for j in range(100):
		if arr[i][j]==1:
			res+=1


print(res)
