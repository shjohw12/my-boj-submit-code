#include<bits/stdc++.h>
#define int long long
#define zmrl(x) (int)((x).size())
#define ahen(x) (x).begin(), (x).end()
#define pb push_back
#define fi first
#define se second
using namespace std;
using pii = pair<int, int>;
using pp = pair<pii, pii>;

int gcd(int x, int y) {
    return y ? gcd(y, x%y) : x;
}

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n; cin>>n;
    vector<pp> P;
    vector<pii> F(n+5, {0,0});
    for (int i=1; i<n; i++) {
        int a,b,p,q; cin>>a>>b>>p>>q;
        P.pb({{a,b},{p,q}});
    }
    F[0] = {1,1};
    int cnt = 1;
    while (cnt < n) {
        for (auto &cur : P) {
            int a = cur.fi.fi, b = cur.fi.se, p = cur.se.fi, q = cur.se.se;
            if ((F[a].fi && F[b].fi) || (!F[a].fi && !F[b].fi)) continue;
            cnt++;
            if (F[a].fi) F[b] = {F[a].fi*q, F[a].se*p};
            else F[a] = {F[b].fi*p, F[b].se*q};
        }
    }

    for (int i=1; i<n; i++) {
        int &za = F[i].fi;
        int &mo = F[i].se;
        int g = gcd(za, mo);
        za/=g; mo/=g;

        if (mo > 1) {
            for (int j=0; j<n; j++) {
                if (i==j) continue;
                F[j].fi *= mo;
            }
            mo = 1;
        }
    }

    for (int i=0; i<n; i++) cout<<F[i].fi<<' ';
    cout<<'\n';
    return 0;
}