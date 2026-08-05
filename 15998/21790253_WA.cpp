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
            continue;
        }
        res = gcd(res, b-a-cur);
        if (res <= b) {
            printf("-1");
            return 0;
        }
        cur = b;
    }
    printf("%lld\n", res);
    return 0;
}