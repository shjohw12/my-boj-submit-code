#include<bits/stdc++.h>
#define zmrl(x) int((x).size())
#define ahen(x) (x).begin(),(x).end()
#define pb push_back
#define mp make_pair
#define fi first
#define se second
using namespace std;
using pii = pair<int,int>;
using ll = long long;
const int sq = 44;

int n;
vector<int> tree[2002<<1][2002];
vector<int> block[2002<<1][50];

int query1d(int x, int le, int ri, int val) {
    int ret=-1;
    while (le%sq>0 && le<=ri) {
        if (zmrl(tree[x][le])) {
            auto it = upper_bound(ahen(tree[x][le]), val);
            if (it != tree[x][le].begin()) ret=max(ret, *prev(it));
        }
        le++;
    }
    while (ri%sq<sq-1 && le<=ri) {
        if (zmrl(tree[x][ri])) {
            auto it = upper_bound(ahen(tree[x][ri]), val);
            if (it != tree[x][ri].begin()) ret=max(ret, *prev(it));
        }
        ri--;
    }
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
    int ret=-1;
    for (x1+=n-1, x2+=n-1; x1<=x2; x1>>=1, x2>>=1) {
        if (x1&1) ret=max(ret, query1d(x1++, le, ri, val));
        if (~x2&1) ret=max(ret, query1d(x2--, le, ri, val));
    }
    return ret;
}

int Find(int t, int le, int cnt, int val) {
    if (!cnt || val==-1) return -1;
    if (cnt==1) return query1d(t, le, le, val);
    if (cnt&1) return max(query(t, t+cnt/2, le, le+cnt/2, val), max(Find(t, le+cnt/2+1, cnt/2, val),
    Find(t+cnt/2+1, le, cnt/2, val)));
    return max(query(t, t+cnt/2-1, le, le+cnt/2, val), max(Find(t+cnt/2, le, cnt/2, val),
    Find(t, le+cnt/2+1, cnt/2-1, val)));
}

int main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int m; cin>>n>>m;
    ll psum[2002][2002];
    vector<ll> zip;
    for (int i=1; i<=n; i++) {
        cin>>psum[i][1];
        zip.pb(psum[i][1]);
        for (int j=1; j<i; j++) {
            zip.pb(psum[j][i-j+1]=psum[i][1]+psum[j][i-j]);
        }
    }

    sort(ahen(zip));
    zip.erase(unique(ahen(zip)), zip.end());

    for (int i=1; i<=n; i++) {
        for (int j=1; j<=n+1-i; j++) {
            int cur = lower_bound(ahen(zip), psum[i][j])-zip.begin();
            tree[i+n-1][j].pb(cur);
            block[i+n-1][j/sq].pb(cur);
        }
        for (int j=0; j<=(n+1-i)/sq; j++) sort(ahen(block[i+n-1][j]));
    }


    for (int i=n-1; i; i--) {
        for (int j=1; j<=n; j++) {
            tree[i][j].resize(zmrl(tree[i<<1][j])+zmrl(tree[i<<1|1][j]));
            merge(ahen(tree[i<<1][j]), ahen(tree[i<<1|1][j]), tree[i][j].begin());
        }
        for (int j=0; j<=n/sq; j++) {
            block[i][j].resize(zmrl(block[i<<1][j])+zmrl(block[i<<1|1][j]));
            merge(ahen(block[i<<1][j]), ahen(block[i<<1|1][j]), block[i][j].begin());
        }
    }

    while (m--) {
        int s,e; ll u;
        cin>>s>>e>>u;
        int r = Find(s, 1, e-s+1, upper_bound(ahen(zip), u)-zip.begin()-1);
        if (r==-1) cout<<"NONE\n";
        else cout<<zip[r]<<'\n';
    }
    return 0;
}