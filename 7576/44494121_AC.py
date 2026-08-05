from collections import deque

m,n=map(int,input().split())
graph=[list(map(int,input().split())) for _ in range(n)]
visited=[[-1]*m for _ in range(n)]

dx=[-1,1,0,0]
dy=[0,0,-1,1]

def bfs():
#     queue=deque()
#     queue.append((x,y))
#     visited[x][y]=0

    while queue:
        x,y=queue.popleft()
        
        for i in range(4):
            nx=x+dx[i]
            ny=y+dy[i]
            if (0<=nx<n) and (0<=ny<m) and (graph[nx][ny]==0) and (visited[nx][ny]==-1):
                queue.append((nx,ny))
                visited[nx][ny]=visited[x][y]+1

queue=deque()

for i in range(n):
    for j in range(m):
        if graph[i][j]==1:
            queue.append((i,j))
            visited[i][j]=0
bfs()


result=0
maximum=0
for i in range(n):
    for j in range(m):
        if graph[i][j]==0 and visited[i][j]==-1:
            result=-1
        if graph[i][j]==0 and visited[i][j]>=0:
            maximum=max(maximum,visited[i][j])
if result==-1:
    print(-1)
else:
    print(maximum)
