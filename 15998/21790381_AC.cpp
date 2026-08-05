#include <bits/stdc++.h>
#define pb push_back
#define fi first
#define se second
using namespace std;
using ll = long long;
using pii = pair <int, int>;
using pll = pair <ll, ll>;

ll gcd(ll a, ll b) {
    return b ? gcd(b, a%b) : a;
}

int main() {
    ll n, cur = 0; scanf("%lld", &n);
    bool flag = false;
    ll res = 1;
    ll bound = 0;
    while (n--) {
        ll a, b; scanf("%lld%lld", &a,&b);
        if (a > 0 || cur + a >= 0) {
            if (cur + a != b) {
                printf("-1");
                return 0;
            }
            cur = b;
            continue;
        }
        if (!flag) {
            res = b-a-cur;
            flag = true;
            cur = b;
            bound = b;
            continue;
        }
        bound = max(bound, b);
        res = gcd(res, b-a-cur);
        if (res <= bound) {
            printf("-1");
            return 0;
        }
        cur = b;
    }
    printf("%lld\n", res);
    return 0;
}