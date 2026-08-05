import sys

n = int(sys.stdin.readline())

le = 1
ri = int(1e5)

here = -1

while le <= ri:
    mid = (le + ri) // 2

    if n <= 6 * mid * (mid - 1) // 2 + 1:
        here = mid
        ri = mid - 1
    else:
        le = mid + 1

print(here)
