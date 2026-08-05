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
    int n; cin>>n;
    pii A[100100];
    set<pii> lall, rall;
    vector<int> lzip;
    for (int i=1; i<=n; i++) {
        int a,b; cin>>a>>b;
        if (a > b) swap(a, b);
        A[i] = {a, b};
        lzip.pb(a);
        lall.insert({a, i});
        rall.insert({b, i});
    }
    sort(ahen(lzip));
    lzip.erase(unique(ahen(lzip)), lzip.end());
    int L; cin>>L;
    set<pii> lcur, rcur;
    int res = 0;
    int cnt = 0;
    for (auto &le : lzip) {
        int ri = le + L;
        while (zmrl(lcur) && lcur.begin()->fi < le) {
            int idx = lcur.begin()->se;
            int x = A[idx].se;
            if (rcur.count({x, idx})) {
                rcur.erase({x, idx});
                cnt--;
            }
            lcur.erase(lcur.begin());
        }
        while (zmrl(lall) && lall.begin()->fi <= ri) {
            lcur.insert(*lall.begin());
            lall.erase(lall.begin());
        }
        while (zmrl(rall) && rall.begin()->fi <= ri) {
            int idx = rall.begin()->se;
            int x = A[idx].fi;
            if (lcur.count({x, idx})) {
                cnt++;
                rcur.insert(*rall.begin());
            }
            rall.erase(rall.begin());
        }
        res = max(res, cnt);
    }
    cout << res << '\n';
    return 0;
}