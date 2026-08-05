#include <bits/stdc++.h>
#define int long long
#define zmrl(x) (int)((x).size())
#define ahen(x) (x).begin(), (x).end()
#define pb push_back
#define fi first
#define se second
using namespace std;
using pii = pair<int, int>;

set<int> s[20020];

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int TC; cin>>TC;
    for (int tc=1; tc<=TC; tc++) {
        for (int i=0; i<20020; i++) s[i].clear();
        int n; cin>>n;
        pii P[3030];
        for (int i=1; i<=n; i++) {
            int a,b; cin>>a>>b;
            a+=10000, b+=10000;
            P[i] = {a, b};
            s[a].insert(b);
        }
        int res = 0;
        for (int i=1; i<n; i++) {
            for (int j=i+1; j<=n; j++) {
                int x1 = P[i].fi, y1 = P[i].se, x2 = P[j].fi, y2 = P[j].se;
                int a = x2-x1, b = y2-y1;
                int x3 = x1+b, y3 = y1-a, x4 = x2+b, y4 = y2-a;
                if (x3<0 || x3>20000 || y3<0 || y3>20000 || x4<0 || x4>20000 || y4<0 || y4>20000) continue;
                if (s[x3].count(y3) && s[x4].count(y4)) {
                    res = max(res, a*a+b*b);
                }
            }
        }
        cout << res << '\n';
    }
    return 0;
}