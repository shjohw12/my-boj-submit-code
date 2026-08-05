#include <bits/stdc++.h>
using namespace std;
#define pb push_back
typedef long long ll;
#define S 1000001

bool notPrime[S + 1];
bool notSquareNN[S]; // 0 = min
vector <ll> v;
int main() {
    v.reserve(80000);
    for (int i = 2; i <= S; i++) {
        if (!notPrime[i]) {
            ll t = i;
            v.pb(t * t);
            for (int j = i * 2; j <= S; j += i) notPrime[j] = true;
        }
    }
    ll a, b;
    scanf("%lld %lld", &a, &b);
    ll res = 0;
    vector <ll>::iterator iter;
    for (iter = v.begin(); iter != v.end(); iter++) {
        ll cur = *iter;
        if (b < cur) break;
        ll r = a % cur, x;
        if (r == 0) x = a;
        else x = a + cur - r;
        while (x <= b) {
            if (!notSquareNN[x - a]) {
                notSquareNN[x - a] = true;
                res++;
            }
            x += cur;
        }
    }
    printf("%lld", b - a + 1 - res);
    return 0;
}