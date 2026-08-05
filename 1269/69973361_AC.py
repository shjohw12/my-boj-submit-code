import sys
lines = list(map(lambda e: e[:-1], sys.stdin.readlines()))

a = set(map(int, lines[1].split()))
b = set(map(int, lines[2].split()))

print(len((a-b)|(b-a)))