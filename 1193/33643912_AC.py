import sys

n = int(sys.stdin.readline())

le = 1
ri = int(1e5)

here = -1

while le <= ri:
    mid = (le + ri) // 2

    if n > mid * (mid - 1) // 2:
        here = mid
        le = mid + 1
    else:
        ri = mid - 1

n -= here * (here - 1) // 2

if here & 1:
    print("{}/{}".format(here + 1 - n, n))
else:
    print("{}/{}".format(n, here + 1 - n))
