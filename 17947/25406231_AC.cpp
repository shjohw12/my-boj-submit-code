#include<bits/stdc++.h>
#define int long long
#define zmrl(x) signed((x).size())
#define ahen(x) (x).begin(),(x).end()
#define pb push_back
#define mp make_pair
#define mt make_tuple
#define fi first
#define se second
using namespace std;
using pi = pair<int,int>;

const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

int Cnt[400400];
int x, sz;
vector<int> v;

int f(int y) {
    int ret = 0;
    int lp=0, rp=y+1;
    while (lp <= y && rp < sz) {
        if (v[rp]-v[lp] > x) {
            ret++; lp++; rp++;
        }
        else rp++;
    }
    return ret;
}

signed main() {
    ios_base::sync_with_stdio(0); cin.tie(0);
    int n,m,k; cin>>n>>m>>k;
    for (int i=1; i<=n<<2; i++) ++Cnt[i%k];
    for (int i=1; i<=m; i++) {
        int a,b; cin>>a>>b;
        --Cnt[a%k]; --Cnt[b%k];
    }
    int a,b; cin>>a>>b;
    x = abs(a%k - b%k);
    --Cnt[a%k]; --Cnt[b%k];
    for (int i=0; i<k; i++) {
        while (Cnt[i]--) {
            v.pb(i);
        }
    }
    sz = zmrl(v);
    int lo=0, hi=sz-1;
    while (hi-lo >= 3) {
        int le = (lo*2+hi)/3, ri = (lo+hi*2)/3;
        if (f(le) <= f(ri)) {
            lo = le+1;
        }
        else {
            hi = ri-1;
        }
    }
    int res = 0;
    for (int i=lo; i<=hi; i++) {
        res = max(res, f(i));
    }
    res = min(res, m-1);
    cout<<res<<'\n';
    return 0;
}