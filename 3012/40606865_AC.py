n = int(input())
s = input()

dp = [[-1] * 205 for _ in range(205)]

def f(l,r):
    if l=='(':
        return 1 if r==')' or r=='?' else 0
    if l=='[':
        return 1 if r==']' or r=='?' else 0
    if l=='{':
        return 1 if r=='}' or r=='?' else 0
    if l=='?':
        if r=='?':
            return 3
        return 1 if r==')' or r==']' or r=='}' else 0
    return 0

def solve(l, r):
    if l>r:
        return 1

    if dp[l][r] != -1:
        return dp[l][r]

    ret = 0

    for i in range(l+1, r+1, 2):
        ret += f(s[l],s[i])*solve(l+1,i-1)*solve(i+1,r)

    dp[l][r] = ret
    return ret


if n%2!=0:
    print(0)
else:
    s = str(solve(0,n-1))
    print(s[-5:])