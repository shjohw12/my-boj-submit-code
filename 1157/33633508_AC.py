import sys

a = [0 for _ in range(26)]

s = sys.stdin.readline().rstrip().upper()

for i in s:
    a[ord(i) - ord("A")] += 1


mx = max(a)

res = "0"

for i in range(26):
    if a[i] == mx:
        if res == "0":
            res = chr(ord("A") + i)
        else:
            print("?")
            exit()


print(res)
