#include<bits/stdc++.h>
#define int long long
#define zmrl(x) signed((x).size())
#define ahen(x) (x).begin(),(x).end()
#define pb push_back
#define mp make_pair
#define fi first
#define se second
using namespace std;
using pii = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

int Cnt[400400];
int ssum[400400];
int psum[400400];

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n,m,k; cin>>n>>m>>k;
    for (int i=1; i<=4*n; i++) ++Cnt[i%k];
    int x;
    for (int i=1; i<=m+1; i++) {
        int a,b; cin>>a>>b;
        --Cnt[a%k]; --Cnt[b%k];
        if (i==m+1) x = abs(a%k - b%k);
    }
    ssum[k] = 0;
    for (int i=k-1; i>=1; i--) {
        ssum[i] = ssum[i+1] + Cnt[i];
    }
    psum[0] = 0;
    for (int i=1; i<=k-1; i++) {
        psum[i] = psum[i-1] + Cnt[i];
    }
    int vcnt = x+x+1<=k-1 ? psum[k-1] : ssum[x+1] + psum[k-x-2];
    int ecnt = 0;
    for (int i=0; i+x+1<=k-1; i++) {
        ecnt += Cnt[i]*ssum[i+x+1];
    }
    cout<<(ecnt==vcnt-1 ? vcnt-1 : vcnt)<<'\n';
    return 0;
}