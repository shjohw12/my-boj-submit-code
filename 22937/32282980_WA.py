import decimal
from decimal import Decimal

for _ in range(int(input())):
	a, b = map(Decimal, input().split(' '))
	s = str(a*b)
	print(s)