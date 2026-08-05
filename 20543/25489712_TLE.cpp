#pragma GCC optimize("Ofast")
#pragma GCC optimize("unroll-loops")
#pragma GCC target("sse,sse2,sse3,ssse3,sse4,popcnt,abm,mmx,avx,tune=native")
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

int n;
int A[2020][2020];
int tree[2020<<1][2020<<1];

void update(int x, int y, int val) {
    tree[x+n-1][y+n-1] = val;
    for (int i=y+n-1>>1; i; i>>=1) tree[x+n-1][i] = tree[x+n-1][i<<1] + tree[x+n-1][i<<1|1];
    for (x=x+n-1>>1; x; x>>=1) {
        for (int i=y+n-1; i; i>>=1) tree[x][i] = tree[x<<1][i] + tree[x<<1|1][i];
    }
}

int sumq1D(int x, int le, int ri) {
    int ret = 0;
    for (le+=n-1, ri+=n-1; le<=ri; le>>=1, ri>>=1) {
        if (le&1) ret += tree[x][le++];
        if (~ri&1) ret += tree[x][ri--];
    }
    return ret;
}

int sumq(int x1, int x2, int le, int ri) {
    x1 = max(x1, 1LL); le = max(le, 1LL);
    int ret = 0;
    for (x1+=n-1, x2+=n-1; x1<=x2; x1>>=1, x2>>=1) {
        if (x1&1) ret += sumq1D(x1++, le, ri);
        if (~x2&1) ret += sumq1D(x2--, le, ri);
    }
    return ret;
}

signed main() {
    ios_base::sync_with_stdio(0); cin.tie(0);
    int m; cin>>n>>m;
    for (int i=1; i<=n; i++) {
        for (int j=1; j<=n; j++) cin>>A[i][j];
    }
    if (m==1) {
        for (int i=1; i<=n; i++) {
            for (int j=1; j<=n; j++) cout<<-A[i][j]<<' ';
            cout<<'\n';
        }
        return 0;
    }
    for (int i=1; i+m/2+1<=n; i++) {
        for (int j=1; j+m/2+1<=n; j++) {
            int r = sumq(i-m/2, i+m/2, j-m/2, j+m/2);
            update(i+m/2, j+m/2, -A[i][j]-r);
        }
    }
    for (int i=1; i<=n; i++) {
        for (int j=1; j<=n; j++) cout<<tree[i+n-1][j+n-1]<<' ';
        cout<<'\n';
    }
    return 0;
}