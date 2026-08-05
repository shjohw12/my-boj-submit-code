#include <bits/stdc++.h>
#define int long long
#define zmrl(x) (int)((x).size())
#define ahen(x) (x).begin(), (x).end()
#define pb push_back
#define fi first
#define se second
using namespace std;
using pii = pair<int, int>;

pii vec[3030][3030];
map<pii, vector<pii> > mp;

int d(pii a, pii b) {
    a.fi -= b.fi; a.se -= b.se;
    return double(a.fi)*a.fi + double(a.se)*a.se;
}

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int TC; cin>>TC;
    for (int tc=1; tc<=TC; tc++) {
        mp.clear();
        int n; cin>>n;
        pii P[3030];
        for (int i=1; i<=n; i++) {
            int a,b; cin>>a>>b;
            P[i] = {a, b};
        }
        for (int i=1; i<n; i++) {
            for (int j=i+1; j<=n; j++) {
                int x = P[i].fi-P[j].fi, y = P[i].se-P[j].se;
                if (x < 0) {
                    vec[i][j] = {-x, -y};
                    mp[{-x, -y}].pb({i, j});
                }
                else {
                    vec[i][j] = {x, y};
                    mp[{x, y}].pb({i, j});
                }
            }
        }
        int res = 0;
        for (auto &cur : mp) {
            bool flag = false;
            for (int i=0; i<zmrl(cur.se)-1; i++) {
                int a = cur.se[i].fi;
                for (int j=i+1; j<zmrl(cur.se); j++) {
                    int b = cur.se[j].fi;
                    pii nv = vec[min(a,b)][max(a,b)];
                    if (nv.fi * cur.fi.fi + nv.se * cur.fi.se == 0) {
                        flag = true;
                        res = max(res, d(P[a], P[b]));
                    }
                    if (flag) break;
                    b = cur.se[j].se;
                    nv = vec[min(a,b)][max(a,b)];
                    if (nv.fi * cur.fi.fi + nv.se * cur.fi.se == 0) {
                        flag = true;
                        res = max(res, d(P[a], P[b]));
                    }
                }
                if (flag) break;
            }
        }
        cout << res << '\n';
    }
    return 0;
}