#pragma GCC optimize("Ofast")
#pragma GCC optimize("unroll-loops")
#pragma GCC target("sse,sse2,sse3,ssse3,sse4,avx,avx2")
#include<bits/stdc++.h>
#define int long long
#define zmrl(x) (int)((x).size())
#define ahen(x) (x).begin(),(x).end()
#define pb push_back
#define mp make_pair
#define fi first
#define se second
using namespace std;
using pii = pair<int,int>;
const int sq = 44, minf = -1e14-1;

int n;
int psum[2002][2002];
vector<int> block[2002<<1][50];
vector<int> block2[2002][50];

int query1d(int x, int le, int ri, int val) {
    int ret=minf;
    while (le<=ri) {
        if (zmrl(block[x][le/sq])) {
            auto it = upper_bound(ahen(block[x][le/sq]), val);
            if (it != block[x][le/sq].begin()) ret=max(ret, *prev(it));
        }
        le+=sq;
    }
    return ret;
}

int query(int x1, int x2, int le, int ri, int val) {
    int ret=minf;
    int tx1=x1, tx2=x2;
    while (le%sq>0 && le<=ri) {
        x1=tx1, x2=tx2;
        while (x1%sq>0 && x1<=x2) {
            if (psum[x1][le]<=val) ret=max(ret, psum[x1][le]);
            ++x1;
        }
        while (x2%sq<sq-1 && x1<=x2) {
            if (psum[x2][le]<=val) ret=max(ret, psum[x2][le]);
            --x2;
        }
        while (x1<=x2) {
            if (zmrl(block2[le][x1/sq])) {
                auto it = upper_bound(ahen(block2[le][x1/sq]), val);
                if (it != block2[le][x1/sq].begin()) ret=max(ret, *prev(it));
            }
            x1+=sq;
        }
        ++le;
    }

    while (ri%sq<sq-1 && le<=ri) {
        x1=tx1, x2=tx2;
        while (x1%sq>0 && x1<=x2) {
            if (psum[x1][ri]<=val) ret=max(ret, psum[x1][ri]);
            ++x1;
        }
        while (x2%sq<sq-1 && x1<=x2) {
            if (psum[x2][ri]<=val) ret=max(ret, psum[x2][ri]);
            --x2;
        }
        while (x1<=x2) {
            if (zmrl(block2[ri][x1/sq])) {
                auto it = upper_bound(ahen(block2[ri][x1/sq]), val);
                if (it != block2[ri][x1/sq].begin()) ret=max(ret, *prev(it));
            }
            x1+=sq;
        }
        --ri;
    }
    x1=tx1, x2=tx2;
    for (x1+=n-1, x2+=n-1; x1<=x2; x1>>=1, x2>>=1) {
        if (x1&1) ret=max(ret, query1d(x1++, le, ri, val));
        if (~x2&1) ret=max(ret, query1d(x2--, le, ri, val));
    }
    return ret;
}

int Find(int t, int le, int cnt, int val) {
    if (!cnt) return minf;
    if (cnt==1) return psum[t][le]<=val ? psum[t][le] : minf;
    if (cnt&1) return max(query(t, t+cnt/2, le, le+cnt/2, val), max(Find(t, le+cnt/2+1, cnt/2, val),
    Find(t+cnt/2+1, le, cnt/2, val)));
    return max(query(t, t+cnt/2-1, le, le+cnt/2, val), max(Find(t+cnt/2, le, cnt/2, val),
    Find(t, le+cnt/2+1, cnt/2-1, val)));
}

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int m; cin>>n>>m;
    for (int i=1; i<=n; i++) {
        cin>>psum[i][1];
        for (int j=1; j<i; j++) {
            psum[j][i-j+1]=psum[i][1]+psum[j][i-j];
        }
    }
    for (int i=1; i<=n; i++) {
        for (int j=1; j<=n+1-i; j++) {
            block2[i][j/sq].pb(psum[j][i]);
        }
        for (int j=0; j<=(n+1-i)/sq; j++) {
            sort(ahen(block2[i][j]));
        }
    }

    for (int i=1; i<=n; i++) {
        for (int j=1; j<=n+1-i; j++) {
            block[i+n-1][j/sq].pb(psum[i][j]);
        }
        for (int j=0; j<=(n+1-i)/sq; j++) sort(ahen(block[i+n-1][j]));
    }
    for (int i=n-1; i; i--) {
        for (int j=0; j<=n/sq; j++) {
            block[i][j].resize(zmrl(block[i<<1][j])+zmrl(block[i<<1|1][j]));
            merge(ahen(block[i<<1][j]), ahen(block[i<<1|1][j]), block[i][j].begin());
        }
    }
    while (m--) {
        int s,e,u; cin>>s>>e>>u;
        int r = Find(s, 1, e-s+1, u);
        if (r==minf) cout<<"NONE\n";
        else cout<<r<<'\n';
    }
    return 0;
}