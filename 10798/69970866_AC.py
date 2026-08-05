import sys
input = lambda: sys.stdin.readline().strip('\n')

arr = [['#' for j in range(15)] for i in range(5)]

for i in range(5):
	li = list(input())
	for j in range(len(li)):
		arr[i][j] = li[j]


for j in range(15):
	for i in range(5):
		if arr[i][j]=='#':
			continue
		print(arr[i][j],end="")