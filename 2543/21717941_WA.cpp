#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
typedef pair <pii, pii> pp; // x, type, end, idx
const int N = 2e5+5, R = 20070713;

vector <pp> v;
set <pii> s;
pii A[N];
int cnt[N], cnt2;
int main() {
    int n; scanf("%d", &n);
    for (int i=1; i<=n; i++) {
        int a,b; scanf("%d%d", &a,&b);
        A[i] = {a,b};
        v.pb({{a,0}, {-b,i}});
        v.pb({{b,1}, {0,i}});
    }
    sort(v.begin(), v.end());
    for (pp cur : v) {
        if (!cur.fi.se) {
            if (!s.empty()) {
                if (!cnt[cur.se.se]++) cnt2++;
            }
            s.insert({cur.fi.fi, cur.se.se});
        }
        else {
            s.erase({A[cur.se.se].fi, cur.se.se});
            if (!s.empty()) {
                if (!cnt[s.begin()->se]++) cnt2++;
            }
        }
    }
    ll res = 1;
    while (cnt2--) res=res*2%R;
    res--;
    if (res < 0) res += R;
    printf("%lld\n", res);
    return 0;
}