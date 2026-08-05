#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int nmax = 2e5+5;

int main() {
    ll n, k;
    scanf("%lld%lld", &n,&k);
    ll left = 1, right = n*n;
    while (left < right) {
        ll mid = (left + right) / 2, cnt = 0;
        for (ll i = 1; i <= n; i++) cnt += min(mid / i, n);
        if (cnt < k) left = mid + 1;
        else if (cnt > k) right = mid;
        else {
            printf("%lld", mid);
            return 0;
        }
        if (right - left == 1 && mid == (left + right) / 2) {
            cnt = 0;
            for (ll i = 1; i <= n; i++) cnt += min(left / i, n);
            printf("%lld", (cnt >= k) ? left : right);
            return 0;
        }
    }
    printf("%lld", right);
    return 0;
}