#include <bits/stdc++.h>
#define int long long
#define pb push_back
#define fi first
#define se second
using namespace std;
using pii = pair <int, int>;
using pp = pair <double, int>;
const int inf = 1e18;

pii A[35]; // <price, value>
map <int, int> m1, m2;
int limit;

void dfs(int cur, int value, int price, map<int, int> &m) {
    auto it = m.find(value);
    if (it == m.end()) m[value] = price;
    else {
        it->se = min(it->se, price);
    }
    if (cur > limit) return;
    dfs(cur+1, value+A[cur].se, price+A[cur].fi, m);
    dfs(cur+1, value, price, m);
}

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n; cin>>n;
    int allvalue = 0;
    for (int i=0; i<n; i++) cin>>A[i].fi;
    for (int i=0; i<n; i++) {
        cin>>A[i].se;
        allvalue += A[i].se;
    }
    int k,m; cin>>k>>m;
    if (k > allvalue) {
        cout<<-1<<'\n';
        return 0;
    }
    int init = 0;
    while (m--) {
        int a; cin>>a;
        init += A[a].fi;
    }
    limit = (n-1)/2;
    dfs(0, 0, 0, m1);
    limit = n-1;
    dfs((n-1)/2+1, 0, 0, m2);
    vector <pii> v2;
    for (const auto &p : m2) {
        v2.pb({p.fi, p.se});
    }
    int res = inf, minprice = inf, pos = v2.size() - 1;
    for (const auto &p : m1) {
        while (pos >= 0 && p.fi + v2[pos].fi >= k) {
            minprice = min(minprice, v2[pos--].se);
        }
        res = min(res, p.se + minprice);
    }
    cout << (res-init < 0 ? 0 : res-init) << '\n';
    return 0;
}