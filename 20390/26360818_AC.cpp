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
using llint = __int128_t;

const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;
const llint unit = 1;



signed main() {
    ios::sync_with_stdio(0); cin.tie(0);
    int n; cin>>n;
    int a,b,c,d; cin>>a>>b>>c>>d;
    int A[10010];
    for (int i=0; i<n; i++) cin>>A[i];
    int v[10010];
    memset(v, 0x3f, sizeof v);
    v[0] = -1;
    int idx = 0;
    int res = 0;
    for (int i=1; i<n; i++) {
        // (val, idx)
        pi mn = mp(inf, 0);
        for (int i=1; i<n; i++) {
            if (v[i] == -1) continue;
            int le = min(idx, i), ri = max(idx, i);
            v[i] = min(unit*v[i], (unit*A[le]*a + unit*A[ri]*b)%c^d);
            pi cur = mp(v[i], i);
            mn = min(mn, cur);
        }
        v[idx=mn.y] = -1;
        res += mn.x;
    }
    cout<<res<<'\n';
    return 0;
}