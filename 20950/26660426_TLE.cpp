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
using ti = tuple<int,int,int>;


signed main() {
    ios::sync_with_stdio(0); cin.tie(0);
    int n; cin>>n;
    vector<ti> v(n);
    for (auto &[a,b,c] : v) cin>>a>>b>>c;
    int R,G,B; cin>>R>>G>>B;
    int res = inf;
    for (int i=1; i<1<<n; i++) {
        int pc = __builtin_popcount(i);
        if (pc == 1 || pc > 7) continue;
        int rsum=0, gsum=0, bsum=0;
        for (int j=0; j<n; j++) {
            if (i & (1<<j)) {
                rsum += get<0>(v[j]);
                gsum += get<1>(v[j]);
                bsum += get<2>(v[j]);
            }
        }
        rsum/=pc; gsum/=pc; bsum/=pc;
        res = min(res, abs(R-rsum)+abs(G-gsum)+abs(B-bsum));
    }
    cout<<res<<'\n';
    return 0;
}