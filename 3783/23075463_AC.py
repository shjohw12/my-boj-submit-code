import decimal
from decimal import Decimal

decimal.getcontext().prec=1000

for _ in range(int(input())):
    n = Decimal(input())**(Decimal(1)/3)
    n = Decimal(n).quantize(Decimal('.'+'0'*500+'1'), rounding=decimal.ROUND_HALF_UP)
    n = str(n)
    print(n[:-491])