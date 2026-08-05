#include <bits/stdc++.h>
#define int long long
#define pb push_back
#define fi first
#define se second
using namespace std;
using pii = pair <int, int>;

int n, tree[1050][1050];

void update(int x, int y) {
    for (int i=(y+n-1)/2; i>0; i/=2) tree[x+n-1][i] = tree[x+n-1][i*2] + tree[x+n-1][i*2+1];
    for (x=(x+n-1)/2; x>0; x/=2) {
        for (int i=y+n-1; i>0; i/=2) tree[x][i] = tree[x*2][i] + tree[x*2+1][i];
    }
}

int query1D(int x, int le, int ri) {
    int ret = 0;
    for (le+=n-1, ri+=n-1; le<=ri; le/=2, ri/=2) {
        if (le&1) ret += tree[x][le++];
        if (!(ri&1)) ret += tree[x][ri--];
    }
    return ret;
}

int query(int x1, int le, int x2, int ri) {
    int ret = 0;
    for (x1+=n-1, x2+=n-1; x1<=x2; x1/=2, x2/=2) {
        if (x1&1) ret += query1D(x1++, le, ri);
        if (!(x2&1)) ret += query1D(x2--, le, ri);
    }
    return ret;
}

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int m; cin>>n>>m;
    for (int i=1; i<=n; i++) {
        for (int j=1; j<=n; j++) cin>>tree[n+i-1][n+j-1];
    }
    for (int i=n; i<2*n; i++) {
        for (int j=n-1; j>0; j--) tree[i][j] = tree[i][j*2] + tree[i][j*2+1];
    }
    for (int i=n-1; i>0; i--) {
        for (int j=1; j<2*n; j++) tree[i][j] = tree[i*2][j] + tree[i*2+1][j];
    }
    while (m--) {
        int w; cin>>w;
        if (!w) {
            int x,y,c; cin>>x>>y>>c;
            tree[x+n-1][y+n-1] = c;
            update(x, y);
            continue;
        }
        int x1,y1,x2,y2; cin>>x1>>y1>>x2>>y2;
        if (x1 > x2) swap(x1, x2);
        if (y1 > y2) swap(y1, y2);
        cout << query(x1, y1, x2, y2) << '\n';
    }
    return 0;
}