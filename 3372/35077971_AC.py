from sys import stdin
from sys import stdout

n = int(stdin.readline());

A = []
dp = [[0 for y in range(100)] for x in range(100)]

for i in range(n):
    A.append(list(map(int, stdin.readline().split())))

dp[0][0] = 1

for i in range(n):
    for j in range(n):
        if A[i][j] > 0:
            if j + A[i][j] < n:
                dp[i][j + A[i][j]] += dp[i][j]
            if i + A[i][j] < n:
                dp[i + A[i][j]][j] += dp[i][j]


stdout.write(str(dp[n-1][n-1]))
