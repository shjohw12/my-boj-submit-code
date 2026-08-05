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
vector<int> tree[2002][2002<<1];
vector<int> block[47][2002<<1];

int query1d(int x, int le, int ri, int val) {
    int ret=-1;
    for (le+=n-1, ri+=n-1; le<=ri; le>>=1, ri>>=1) {
        if (le&1) {
            if (zmrl(tree[x][le])) {
                auto it = upper_bound(ahen(tree[x][le]), val);
                if (it!=tree[x][le].begin()) ret=max(ret, *prev(it));
            }
            le++;
        }
        if (~ri&1) {
            if (zmrl(tree[x][ri])) {
                auto it = upper_bound(ahen(tree[x][ri]), val);
                if (it!=tree[x][ri].begin()) ret=max(ret, *prev(it));
            }
            ri--;
        }
    }
    return ret;
}

int queryblock(int x, int le, int ri, int val) {
    int ret=-1;
    for (le+=n-1, ri+=n-1; le<=ri; le>>=1, ri>>=1) {
        if (le&1) {
            if (zmrl(block[x][le])) {
                auto it = upper_bound(ahen(block[x][le]), val);
                if (it!=block[x][le].begin()) ret=max(ret, *prev(it));
            }
            le++;
        }
        if (~ri&1) {
            if (zmrl(block[x][ri])) {
                auto it = upper_bound(ahen(block[x][ri]), val);
                if (it!=block[x][ri].begin()) ret=max(ret, *prev(it));
            }
            ri--;
        }
    }
    return ret;
}

int query(int x1, int x2, int le, int ri, int val) {
    int ret=-1;
    while (x1%sq>0 && x1<=x2) ret=max(ret, query1d(x1++, le, ri, val));
    while (x2%sq<sq-1 && x1<=x2) ret=max(ret, query1d(x2--, le, ri, val));
    while (x1<=x2) {
        ret=max(ret, queryblock(x1/sq, le, ri, val));
        x1+=sq;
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
        for (int j=1; j<i; j++) zip.pb(psum[j][i-j+1]=psum[i][1]+psum[j][i-j]);
    }
    sort(ahen(zip));
    zip.erase(unique(ahen(zip)), zip.end());

    for (int i=1; i<=n; i++) {
        for (int j=1; j<=n+1-i; j++) {
            tree[i][j+n-1].pb(lower_bound(ahen(zip), psum[i][j])-zip.begin());
        }
        for (int j=n-1; j; j--) {
            tree[i][j].resize(zmrl(tree[i][j<<1])+zmrl(tree[i][j<<1|1]));
            merge(ahen(tree[i][j<<1]), ahen(tree[i][j<<1|1]), tree[i][j].begin());
        }
    }

    for (int i=1; i<=n; i++) {
        int cur=i/sq;
        for (int j=1; j<n<<1; j++) {
            block[cur][j].insert(block[cur][j].end(), ahen(tree[i][j]));
        }
    }

    int lim=n/sq;
    for (int i=0; i<=lim; i++) {
        for (int j=1; j<n<<1; j++) {
            sort(ahen(block[i][j]));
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