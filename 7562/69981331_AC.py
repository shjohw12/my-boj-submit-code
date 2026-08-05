from collections import deque
import sys
# sys.setrecursionlimit(10**6)
lines = list(map(lambda e: e[:-1], sys.stdin.readlines()))

dx = [-2, -2, -1, -1, 1, 1, 2, 2]
dy = [-1, 1, -2, 2, -2, 2, -1, 1]

T = int(lines[0])
for t in range(T):
	n = int(lines[3*t+1])
	sx,sy = map(int, lines[3*t+2].split())
	lx,ly = map(int, lines[3*t+3].split())
	
	dist = [10**9 for _ in range(n*n)]
	dist[sx*n+sy] = 0

	que = deque()
	que.append((sx,sy))
	while len(que)>0:
		x,y = que.popleft()
		
		for d in range(8):
			nx = x + dx[d]
			ny = y + dy[d]
			if nx>=0 and ny>=0 and nx<n and ny<n and dist[nx*n+ny] > dist[x*n+y] + 1:
				dist[nx*n+ny] = dist[x*n+y] + 1
				que.append((nx, ny))
	print(dist[lx*n+ly])
