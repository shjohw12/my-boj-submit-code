import sys
input = lambda: sys.stdin.readline().strip('\n')

n, m = map(int, input().split())
arr = [0 for i in range(n)]
for i in range(m):
	a,b,c = map(int, input().split())
	for j in range(a-1,b):
		arr[j]=c
		
print(*arr)
