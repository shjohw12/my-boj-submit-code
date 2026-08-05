#include <stdio.h>
using namespace std;
#define ll long long
#define SIZE 15000000
ll A[SIZE];
ll n, p, q;

ll f(ll d)
{
    if (d < SIZE) {
        if (A[d]) return A[d];
        return A[d] = f(d / p) + f(d / q);
    }
    return f(d / p) + f(d / q);
}

int main()
{
    scanf("%lld %lld %lld", &n, &p, &q);
    A[0] = 1;
    A[1] = 2;
    printf("%lld", f(n));
    return 0;
}