import sys
input = lambda: sys.stdin.readline().strip('\n')

T = int(input())

for t in range(T):
	C = int(input())
	a,b,c,d=0,0,0,0
	while C>=25:
		C-=25
		a+=1
	while C>=10:
		C-=10
		b+=1
	while C>=5:
		C-=5
		c+=1
	while C>=1:
		C-=1
		d+=1
	print(a,b,c,d)