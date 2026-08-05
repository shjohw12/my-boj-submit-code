#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int nmax = 3e5+5;

pii jw[nmax];
multiset <int> bag;
int main() {
    int n, k;
    scanf("%d%d", &n,&k);
    for (int i = 0; i < n; i++) {
        int a, b;
        scanf("%d%d", &a,&b);
        jw[i] = {b, a};
    }
    sort(jw, jw+n, greater<pii>());
    while (k--) {
        int a;
        scanf("%d", &a);
        bag.insert(a);
    }
    ll res = 0;
    for (int i = 0; i < n; i++) {
        auto p = lower_bound(bag.begin(), bag.end(), jw[i].se);
        if (p == bag.end()) continue;
        res += jw[i].fi;
        bag.erase(p);
        if (bag.size() == 0) break;
    }
    printf("%lld", res);
    return 0;
}