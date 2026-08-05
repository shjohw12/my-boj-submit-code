import sys
lines = list(map(lambda e: e[:-1], sys.stdin.readlines()))

n = int(lines[0])

arr = list(map(lambda e: e.split(), lines[1:]))
arr.sort(key=lambda x: int(x[0]))
for e in arr:
	print(e[0], e[1])