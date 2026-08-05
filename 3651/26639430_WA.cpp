#include<bits/stdc++.h>
#define int long long
#define sz(x) (int)(x).size()
#define all(x) (x).begin(),(x).end()
#define pb push_back
#define mp make_pair
#define mt make_tuple
#define x first
#define y second
using namespace std;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;



signed main() {
    ios::sync_with_stdio(0); cin.tie(0);
    int comb[60][60];
    comb[0][0] = 1;
    for (int i=1; i<60; i++) {
        comb[i][0] = 1;
        for (int j=1; j<=i; j++) {
            comb[i][j] = comb[i-1][j-1] + comb[i-1][j];
        }
    }
    int m; cin>>m;
    vector<pi> res;
    for (int i=2; i<60; i++) {
        for (int j=1; j<=i/2; j++) {
            if (comb[i][j]==m) {
                res.pb(mp(i,j)); res.pb(mp(i,i-j));
                break;
            }
        }
    }
    sort(all(res));
    cout<<sz(res)<<'\n';
    for (auto &i : res) cout<<i.x<<' '<<i.y<<'\n';
    return 0;
}