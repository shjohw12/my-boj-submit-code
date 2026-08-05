#include <bits/stdc++.h>
#define int long long
#define zmrl(x) (int)((x).size())
#define ahen(x) (x).begin(), (x).end()
#define pb push_back
#define fi first
#define se second
using namespace std;
using pii = pair<int, int>;

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n,m; cin>>n>>m;
    priority_queue<int> xpq, ypq;
    vector<pii> p;
    for (int i=1; i<=m; i++) {
        int y,x; cin>>y>>x;
        p.pb({x, y});
        xpq.push(x); ypq.push(y);
    }
    while (zmrl(xpq) > (m+1)/2) xpq.pop();
    while (zmrl(ypq) > (m+1)/2) ypq.pop();
    int xmid = xpq.top(), ymid = ypq.top();
    int res = 0;
    for (auto &cur : p) {
        res += abs(xmid-cur.fi) + abs(ymid-cur.se);
    }
    cout << res << '\n';
    return 0;
}