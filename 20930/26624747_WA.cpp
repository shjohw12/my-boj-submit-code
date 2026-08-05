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
using pp = pair<pi,int>;

int root[200200];
pp X[200200], Y[200200];

int Find(int x) {
    return root[x] == x ? x : root[x] = Find(root[x]);
}

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);
    int n,q; cin>>n>>q;
    for (int i=1; i<=n; i++) {
        cin>>X[i].x.x>>Y[i].x.x>>X[i].x.y>>Y[i].x.y;
        if (X[i].x.y < X[i].x.x) swap(X[i].x.x, X[i].x.y);
        if (Y[i].x.y < Y[i].x.x) swap(Y[i].x.x, Y[i].x.y);
        root[i] = X[i].y = Y[i].y = i;
    }
    sort(X+1, X+n+1, [](pp &p1, pp &p2) {
        return p1.x.x != p2.x.x ? p1.x.x < p2.x.x : p1.x.y > p2.x.y;
    });
    sort(Y+1, Y+n+1, [](pp &p1, pp &p2) {
        return p1.x.x != p2.x.x ? p1.x.x < p2.x.x : p1.x.y > p2.x.y;
    });
    for (int i=1; i<n; i++) {
        if (X[i+1].x.x <= X[i].x.y) {
            int fa = Find(X[i].y), fb = Find(X[i+1].y);
            if (fa != fb) {
                root[fa] = fb;
            }
        }
    }
    for (int i=1; i<n; i++) {
        if (Y[i+1].x.x <= Y[i].x.y) {
            int fa = Find(Y[i].y), fb = Find(Y[i+1].y);
            if (fa != fb) {
                root[fa] = fb;
            }
        }
    }
    while (q--) {
        int a,b; cin>>a>>b;
        a = Find(a), b = Find(b);
        cout<<(a==b)<<'\n';
    }
    return 0;
}