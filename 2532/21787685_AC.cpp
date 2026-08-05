#include <bits/stdc++.h>
#define pb push_back
#define fi first
#define se second
using namespace std;
using ll = long long;
using pii = pair <int, int>;
using pll = pair <ll, ll>;

const int N = 1e6+5;

pii A[N];
set <pii> s;
vector <int> v;

int main() {
    int n, idx=0; scanf("%d", &n);
    for (int i=1; i<=n; i++) {
        int a,b,c; scanf("%d%d%d", &a,&b,&c);
        if (!s.count({b, c})) {
            s.insert({b, c});
            A[++idx] = {b, c};
        }
    }
    n = idx;
    sort(A+1, A+n+1, [&](const pii &p1, const pii &p2) {
        return p1.fi != p2.fi ? p1.fi < p2.fi : p1.se > p2.se;
    });
    v.pb(A[1].se);
    int res = 1;
    for (int i=2; i<=n; i++) {
        int idx = upper_bound(v.begin(), v.end(), A[i].se, greater<int>()) - v.begin();
        if (idx == v.size()) {
            v.pb(A[i].se);
            res = v.size();
        }
        else v[idx] = A[i].se;
    }
    printf("%d\n", res);
    return 0;
}