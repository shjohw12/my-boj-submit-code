#include <bits/stdc++.h>
#define int long long
#define pb push_back
#define fi first
#define se second
using namespace std;
using pii = pair <int, int>;
using pp = pair <pii, pii>;
const int N = 3e4;

vector <pp> v;
int cnt[N*4+100], len[N*4+100];

void update(int node, int st, int en, int le, int ri, int val) {
    if (st > ri || en < le) return;
    if (le <= st && en <= ri) cnt[node] += val;
    else {
        update(node*2, st, (st+en)/2, le, ri, val);
        update(node*2+1, (st+en)/2+1, en, le, ri, val);
    }
    if (cnt[node]) {
        len[node] = en-st+1;
    }
    else {
        len[node] = (st == en) ? 0 : len[node*2] + len[node*2+1];
    }
}

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n; cin>>n;
    for (int i=1; i<=n; i++) {
        int x1,y1,x2,y2; cin>>x1>>y1>>x2>>y2;
        v.pb({{x1, 1}, {y1, y2-1}});
        v.pb({{x2, -1}, {y1, y2-1}});
    }
    sort(v.begin(), v.end());
    int le = 0, ri = 0, res = 0;
    for (const auto &cur : v) {
        ri = cur.fi.fi;
        res += len[1]*(ri-le);
        update(1, 0, N, cur.se.fi, cur.se.se, cur.fi.se);
        le = ri;
    }
    cout << res << '\n';
    return 0;
}