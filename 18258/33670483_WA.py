from sys import stdin
from sys import stdout
from collections import deque

que = deque()

n = int(stdin.readline())

for _ in range(n):
    s = stdin.readline().rstrip()
    if s.count(" "):
        s, x = s.split()
        que.appendleft(int(x))
    else:
        if s == "pop":
            if len(que) == 0:
                stdout.write("-1\n")
            else:
                stdout.write("%d\n" % que.popleft())
        elif s == "size":
            stdout.write("%d\n" % len(que))
        elif s == "empty":
            stdout.write("%d\n" % (1 if len(que) == 0 else 0))
        else:
            if len(que) == 0:
                stdout.write("-1\n")
            else:
                stdout.write("%d\n" % (que[0] if s == "back" else que[-1]))
