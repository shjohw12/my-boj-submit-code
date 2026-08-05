#include <stdio.h>
using namespace std;
typedef long long ll;

ll P[16] = {1,};
ll power_10(int k)
{
    if (P[k]) return P[k];
    return P[k] = power_10(k - 1) * 10;
}

int f(ll n, int coin)
{
    ll tmp = n;
    int len = 0;
    while (tmp > 0) {
        tmp /= 10;
        len++;
    }
    if (len <= 1) return coin + n;
    ll a = power_10(len - 1);
    if (len % 2 != 0) {
        return f(n % a, coin + (n / a));
    }
    ll b = a / 10;
    int min = f(n % a, coin + (n / a));
    if ((n -= 25*b) >= 0) {
        int t = f(n, coin + 1);
        if (t < min) min = t;
    }
    return min;
}

int main()
{
    int T;
    scanf("%d", &T);
    while (T--) {
        ll t;
        scanf(" %lld", &t);
        printf("%d\n", f(t, 0));
    }
    return 0;
}