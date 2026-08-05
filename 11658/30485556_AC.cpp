#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

const int N = 1050;

int n;
int tree[N<<1][N<<1];

void update(int x, int y, int val) {
    tree[x+n-1][y+n-1] = val;

    // leaf node
    for (int j=(y+n-1)>>1; j; j>>=1) {
        tree[x+n-1][j] = tree[x+n-1][j<<1] + tree[x+n-1][j<<1|1];
    }

    for (int i=(x+n-1)>>1; i; i>>=1) {
        for (int j=y+n-1; j; j>>=1) {
            tree[i][j] = tree[i<<1][j] + tree[i<<1|1][j];
        }
    }

    // for (int i=x+n-1; i; i>>=1) {
        // for (int j=y+n-1; j; j>>=1) {
            // tree[i][j] += val;
        // }
    // }
}

int ysumq(int x, int le, int ri) {
    int ret = 0;
    for (le+=n-1, ri+=n-1; le<=ri; le>>=1, ri>>=1) {
        if (le&1) ret += tree[x][le++];
        if (~ri&1) ret += tree[x][ri--];
    }
    return ret;
}

int sumq(int x1, int x2, int le, int ri) {
    int ret = 0;
    for (x1+=n-1, x2+=n-1; x1<=x2; x1>>=1, x2>>=1) {
        if (x1&1) ret += ysumq(x1++, le, ri);
        if (~x2&1) ret += ysumq(x2--, le, ri);
    }
    return ret;
}

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int m; cin>>n>>m;

    for (int i=1; i<=n; i++) {
        for (int j=1; j<=n; j++) {
            cin>>tree[i+n-1][j+n-1];
        }
    }

    // leaf node
    for (int i=n+n-1; i; i--) {
        for (int j=n-1; j; j--) {
            tree[i][j] = tree[i][j<<1] + tree[i][j<<1|1];
        }
    }

    for (int i=n-1; i; i--) {
        for (int j=n+n-1; j; j--) {
            tree[i][j] = tree[i<<1][j] + tree[i<<1|1][j];
        }
    }

    while (m--) {
        int t; cin>>t;
        if (t == 0) {
            int x,y,c; cin>>x>>y>>c;
            update(x,y,c);
        }
        else {
            int x1,y1,x2,y2; cin>>x1>>y1>>x2>>y2;
            cout<<sumq(x1,x2,y1,y2)<<'\n';
        }
    }

    return 0;
}