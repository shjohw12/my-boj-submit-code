import sys
lines = list(map(lambda e: e[:-1], sys.stdin.readlines()))
n = int(lines[0])
print(min(lines[1:n+1],key=lambda e: int(e.split()[1])))