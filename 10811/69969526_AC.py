import sys
input = lambda: sys.stdin.readline().strip('\n')

n,m = map(int, input().split())

arr = [i for i in range(n)]

for i in range(m):
	a,b = map(int, input().split())
	a-=1
	b-=1
	arr[a:b+1] = arr[b:a-1:-1] if a-1!=-1 else arr[b::-1]
	

print(*list(map(lambda e:e+1, arr)))