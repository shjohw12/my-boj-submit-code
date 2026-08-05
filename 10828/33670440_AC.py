from sys import stdin
from sys import stdout

n = int(stdin.readline())

st = []

for _ in range(n):
    s = stdin.readline().rstrip()
    if s.count(" "):
        s, x = s.split()
        st.append(int(x))
    else:
        if s == "pop":
            if len(st) == 0:
                stdout.write("-1\n")
            else:
                stdout.write("%d\n" % st.pop())
        elif s == "size":
            stdout.write("%d\n" % len(st))
        elif s == "empty":
            stdout.write("%d\n" % (1 if len(st) == 0 else 0))
        else:
            if len(st) == 0:
                stdout.write("-1\n")
            else:
                stdout.write("%d\n" % st[-1])
