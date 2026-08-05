#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int N = 2e5+5;

int main() {
    ll n;
    scanf("%lld", &n);
    if (n < 5) {
        ll cnt = 0;
        for (ll i=1; i<=n; i++) {
            for (ll j=1; j<=n; j+=i) cnt++;
        }
        printf("%lld\n", cnt);
        return 0;
    }
    ll res = 2*n-1, prev = n-1;
    for (ll i=2;; i++) {
        if (i > prev) break;
        ll q = (n-1)/i;
        if (i == prev) {
            res += q;
            break;
        }
        res += q + (prev-q)*(i-1);
        prev = q;
    }
    printf("%lld\n", res);
    return 0;
}