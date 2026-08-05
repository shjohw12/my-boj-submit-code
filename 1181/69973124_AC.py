import sys
lines = list(map(lambda e: e[:-1], sys.stdin.readlines()))

n = int(lines[0])

arr = lines[1:]
arr = list(set(arr))
arr.sort(key=lambda x:(len(x), x))
print(*arr,sep="\n")
