import sys
sys.setrecursionlimit(10**4)
lines = list(map(lambda e: e[:-1], sys.stdin.readlines()))

n,m=map(int,lines[0].split())
co = [(0,0) for _ in range(n)]
for i in range(n):
	co[i] = tuple(map(int,lines[i+1].split()))

par = [-1 for _ in range(n)]

def Find(x):
	if par[x] == -1:
		return x
	par[x] = Find(par[x])
	return par[x]

def Union(x,y):
	x=Find(x);y=Find(y)
	if x!=y:
		par[x] = y

def getdist(x,y):
	return ((co[x][0]-co[y][0])**2+(co[x][1]-co[y][1])**2)**0.5

for i in range(1+n, 1+n+m):
	x,y=map(int,lines[i].split())
	x-=1;y-=1
	Union(x,y)

fs = set([Find(i) for i in range(n)])

ds = []

for i in range(n):
	for j in range(i+1, n):
		if Find(i)!=Find(j):
			ds.append(getdist(i,j))

ds.sort()

print("0.00" if len(fs) == 1 else "{:.2f}".format(sum(ds[:len(fs)-1])))