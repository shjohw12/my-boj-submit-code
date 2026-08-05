import sys
sys.setrecursionlimit(987654321)
lines = list(map(lambda e: e[:-1], sys.stdin.readlines()))

arr = list(map(int, lines[0].split()))
m = max(arr)
print(len(list(filter(lambda e: m-e<=1000, arr)))-1)
