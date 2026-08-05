import decimal
from decimal import Decimal

decimal.getcontext().prec=1000

for _ in range(int(input())):
	a, b = map(Decimal, input().split(' '))
	print(format(a*b,'.18f'))