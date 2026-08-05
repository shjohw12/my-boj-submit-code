#include <stdio.h>
using namespace std;
#define ll long long
#define SIZE 60000000
ll A[SIZE];
ll n, p, q, x, y;

ll f(ll d)
{
    if (d <= 0) return 1;
    if (d < SIZE) {
        if (A[d]) return A[d];
        return A[d] = f(d / p - x) + f(d / q - y);
    }
    return f(d / p - x) + f(d / q - y);
}

int main()
{
    scanf("%lld %lld %lld %lld %lld", &n, &p, &q, &x, &y);
    printf("%lld", f(n));
    return 0;
}