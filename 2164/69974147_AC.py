from collections import deque
import sys
lines = list(map(lambda e: e[:-1], sys.stdin.readlines()))

n = int(lines[0])

deq = deque(range(n))
while len(deq)>1:
	deq.popleft()
	deq.append(deq.popleft())

print(deq[0]+1)