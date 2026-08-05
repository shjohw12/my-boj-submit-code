#include <bits/stdc++.h>
#define int long long
#define zmrl(x) (int)((x).size())
#define ahen(x) (x).begin(), (x).end()
#define pb push_back
#define fi first
#define se second
using namespace std;
using pii = pair<int, int>;
const int inf = 1e7;
const int iinf = 1e18;

int lup[1001000], ldown[1001000], rup[1001000], rdown[1001000];

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int TC; cin>>TC;
    for (int tc=1; tc<=TC; tc++) {
        int n,m; cin>>n>>m;
        vector<int> lv,rv;
        for (int i=1; i<=n; i++) {
            int a; cin>>a;
            lv.pb(a);
        }
        for (int i=1; i<=m; i++) {
            int a; cin>>a;
            rv.pb(a);
        }
        sort(ahen(lv)); sort(ahen(rv));
        lup[0] = inf - lv[0];
        for (int i=1; i<zmrl(lv); i++) {
            lup[i] = lup[i-1] + inf - lv[i];
        }
        ldown[0] = lv[0] + inf;
        for (int i=1; i<zmrl(lv); i++) {
            ldown[i] = ldown[i-1] + lv[i] + inf;
        }
        rup[0] = inf - rv[0];
        for (int i=1; i<zmrl(rv); i++) {
            rup[i] = rup[i-1] + inf - rv[i];
        }
        rdown[0] = rv[0] + inf;
        for (int i=1; i<zmrl(rv); i++) {
            rdown[i] = rdown[i-1] + rv[i] + inf;
        }
        int resd = iinf, resh;
        for (int i=0; i<zmrl(lv); i++) {
            int ld = lup[i] - (inf - lv[i])*(i+1) + ldown[zmrl(lv)-1] - ldown[i] - (zmrl(lv)-(i+1))*(lv[i]+inf);
            int idx = upper_bound(ahen(rv), lv[i]) - rv.begin() - 1;
            int rd;
            if (idx < 0) rd = rdown[zmrl(rv)-1] - zmrl(rv)*(lv[i]+inf);
            else rd = rup[idx] - (inf - lv[i])*(idx+1) + rdown[zmrl(rv)-1] - rdown[idx] - (zmrl(rv)-(idx+1))*(lv[i]+inf);
            if (LONG_LONG_MAX/ld < m || LONG_LONG_MAX/rd < n) continue;
            int curd = ld*m + rd*n;
            if (curd < 0) continue;
            if (curd < resd || (curd == resd && lv[i] < resh)) {
                resd = curd;
                resh = lv[i];
            }
        }
        for (int i=0; i<zmrl(rv); i++) {
            int rd = rup[i] - (inf - rv[i])*(i+1) + rdown[zmrl(rv)-1] - rdown[i] - (zmrl(rv)-(i+1))*(rv[i]+inf);
            int idx = upper_bound(ahen(lv), rv[i]) - lv.begin() - 1;
            int ld;
            if (idx < 0) ld = ldown[zmrl(lv)-1] - zmrl(lv)*(rv[i]+inf);
            else ld = lup[idx] - (inf - rv[i])*(idx+1) + ldown[zmrl(lv)-1] - ldown[idx] - (zmrl(lv)-(idx+1))*(rv[i]+inf);
            if (LONG_LONG_MAX/ld < m || LONG_LONG_MAX/rd < n) continue;
            int curd = ld*m + rd*n;
            if (curd < 0) continue;
            if (curd < resd || (curd == resd && rv[i] < resh)) {
                resd = curd;
                resh = rv[i];
            }
        }
        cout << resh << ".0\n";
    }
    return 0;
}