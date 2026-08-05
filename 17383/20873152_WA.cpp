#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int N = 1e5+5;
const int inf = 1e9;

map <ll, ll> m;
ll A[N];
int main() {
    ll n;
    scanf("%lld", &n);
    ll le = inf, ri = 1, res;
    for (int i=0; i<n; i++) {
        ll a;
        scanf("%lld", &a);
        A[i] = a;
        le = min(le, a), ri = max(ri, a);
    }
    ri *= n;
    while (le <= ri) {
        ll mid = (le+ri)/2;
        m.clear();
        for (ll i=0; i<n; i++) {
            m[A[i] / mid + ((A[i] % mid) ? 1 : 0)]++;
        }
        if (!m[1]) {
            le = mid+1;
            continue;
        }
        ll cur;
        if (!(cur = m[1])) {
            le = mid+1;
            continue;
        }
        cur -= 1;
        bool fail = false;
        for (pll p : m) {
            if (p.fi <= 2) continue;
            if (cur >= p.fi - 2) {
                cur -= p.fi - 2;
                continue;
            }
            fail = true;
            break;
        }
        if (fail) {
            le = mid+1;
            continue;
        }
        ri = mid-1, res = mid;
    }
    printf("%lld\n", res);
    return 0;
}