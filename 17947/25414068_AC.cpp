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

signed main() {
    ios_base::sync_with_stdio(0); cin.tie(0);
    int n,m,k; cin>>n>>m>>k;
    for (int i=1; i<=4*n; i++) Cnt[i%k]++;
    for (int i=1; i<=m; i++) {
        int a,b; cin>>a>>b;
        Cnt[a%k]--; Cnt[b%k]--;
    }
    int a,b; cin>>a>>b;
    Cnt[a%k]--; Cnt[b%k]--;
    int x = abs(a%k - b%k);
    vector<int> v;
    for (int i=0; i<k; i++) {
        while (Cnt[i]--) v.pb(i);
    }
    int sz = zmrl(v);
    int lp=0, rp=sz/2;
    int res = 0;
    while (lp<sz/2 && rp<sz) {
        if (v[rp]-v[lp] > x) {
            lp++; rp++; res++;
        }
        else rp++;
    }
    cout<<min(res, m-1)<<'\n';
    return 0;
}