from functools import reduce
import sys
lines = list(map(lambda e: e[:-1], sys.stdin.readlines()))

n = int(lines[0])

arr = []

for t in range(1, 1+n):
	a = int(lines[t])
	if a!=0:
		arr.append(a)
	else:
		arr.pop()

print(reduce(lambda x,y:x+y, arr, 0))