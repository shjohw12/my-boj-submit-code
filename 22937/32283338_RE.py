import decimal
from decimal import Decimal

decimal.getcontext().prec=1000

for _ in range(int(input())):
	a,b = map(Decimal, input().split(' '))
	s,t = str(a*b).split('.')
	while len(t) < 18 :
		t += '0'
	print(s+'.'+t)