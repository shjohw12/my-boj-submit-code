import sys

a = int(sys.stdin.readline())
b = sys.stdin.readline().rstrip()

def c2i(c):
    return int(c) - int('0')

c,d,e, = map(c2i, b)

print(a*e)
print(a*d)
print(a*c)
print(a*int(b))