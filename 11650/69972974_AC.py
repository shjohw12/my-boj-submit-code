import sys
lines = list(map(lambda e: e[:-1], sys.stdin.readlines()))

n = int(lines[0])

arr = list(map(lambda e:tuple(map(int, e.split())), lines[1:1+n]))
arr.sort()
for e in arr:
	print(e[0], e[1], sep=" ")