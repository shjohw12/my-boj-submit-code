import decimal
from decimal import Decimal

for _ in range(int(input())):
	a, b = map(Decimal, input().split(' '))
	if a*b==0:
		print("0.000000000000000000")
	else:
		print(a*b)