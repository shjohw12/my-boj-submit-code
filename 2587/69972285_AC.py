import sys
from functools import reduce
arr = list(map(lambda line : int(line[:-1]) ,sys.stdin.readlines()))
sum=reduce(lambda x,y:x+y, arr)
print(sum//5)
arr.sort()
print(arr[2])