import decimal
from decimal import Decimal

decimal.getcontext().prec=1000

for _ in range(int(input())):
	n = Decimal(input())**(Decimal(1)/3)
	a = "%.500f" % n
	print(a[:-490])