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

int n;
vector<int> tree[4002][4002];

int query1D(int x, int le, int ri, int val) {
    int ret=-1;
    for (le+=n-1, ri+=n-1; le<=ri; le>>=1, ri>>=1) {
        if (le&1 && zmrl(tree[x][le])) {
            auto it = upper_bound(ahen(tree[x][le]), val);
            if (it!=tree[x][le].begin()) ret=max(ret, *prev(it));
            le++;
        }
        if (~ri&1 && zmrl(tree[x][ri])) {
            auto it = upper_bound(ahen(tree[x][ri]), val);
            if (it!=tree[x][ri].begin()) ret=max(ret, *prev(it));
            ri--;
        }
    }
    return ret;
}

int query(int x1, int x2, int le, int ri, int val) {
    int ret=-1;
    for (x1+=n-1, x2+=n-1; x1<=x2; x1>>=1, x2>>=1) {
        if (x1&1) {
            ret=max(ret, query1D(x1++, le, ri, val));
        }
        if (~x2&1) {
            ret=max(ret, query1D(x2--, le, ri, val));
        }
    }
    return ret;
}

int Find(int Top, int Left, int L, int val) {
    if (!L || val==-1) return -1;
    if (L==1) return query1D(Top, Left, Left, val);
    if (L&1) return max(query(Top, Top+L/2, Left, Left+L/2, val), max(Find(Top, Left+L/2+1, L/2, val),
    Find(Top+L/2+1, Left, L/2, val)));
    return max(query(Top, Top+L/2-1, Left, Left+L/2, val), max(Find(Top+L/2, Left, L/2, val),
    Find(Top, Left+L/2+1, L/2-1, val)));
}

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int m; cin>>n>>m;
    ll psum[2002][2002];
    vector<ll> zip;
    for (int i=1; i<=n; i++) {
        cin>>psum[i][1];
        zip.pb(psum[i][1]);
        for (int j=1; j<i; j++) zip.pb(psum[j][i-j+1]=psum[i][1]+psum[j][i-j]);
    }
    sort(ahen(zip));
    zip.erase(unique(ahen(zip)), zip.end());

    for (int i=1; i<=n; i++) {
        for (int j=1; j<=n+1-i; j++) {
            tree[i+n-1][j+n-1].pb(lower_bound(ahen(zip), psum[i][j])-zip.begin());
        }
    }

    for (int i=n; i<n<<1; i++) {
        for (int j=n-1; j; j--) {
            tree[i][j].resize(zmrl(tree[i][j<<1])+zmrl(tree[i][j<<1|1]));
            merge(ahen(tree[i][j<<1]), ahen(tree[i][j<<1|1]), tree[i][j].begin());
        }
    }
    for (int i=n-1; i; i--) {
        for (int j=1; j<n<<1; j++) {
            tree[i][j].resize(zmrl(tree[i<<1][j])+zmrl(tree[i<<1|1][j]));
            merge(ahen(tree[i<<1][j]), ahen(tree[i<<1|1][j]), tree[i][j].begin());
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