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
int A[N][N];
int tree[N][N];

int sumq(int x, int y) {
    int ret = 0;
    for (int i=x; i; i^=i&-i) {
        for (int j=y; j; j^=j&-j) {
            ret += tree[i][j];
        }
    }
    return ret;
}

void update(int x, int y, int val) {
    for (int i=x; i<=n; i+=i&-i) {
        for (int j=y; j<=n; j+=j&-j) {
            tree[i][j] += val;
        }
    }
}

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int m; cin>>n>>m;

    for (int i=1; i<=n; i++) {
        for (int j=1; j<=n; j++) {
            cin>>A[i][j];
            tree[i][j] = A[i][j];
        }
    }

    for (int i=1; i<=n; i++) {
        for (int j=1; j<=n; j++) {
            int jj = j + (j&-j);
            if (jj <= n) {
                tree[i][jj] += tree[i][j];
            }
        }
    }

    for (int i=1; i<=n; i++) {
        int ii = i + (i&-i);
        if (ii <= n) {
            for (int j=1; j<=n; j++) {
                tree[ii][j] += tree[i][j];
            }
        }
    }

    while (m--) {
        int t; cin>>t;
        if (t == 0) {
            int x,y,c; cin>>x>>y>>c;
            int d = c - A[x][y];
            A[x][y] = c;
            update(x,y,d);
        }
        else {
            int x1,y1,x2,y2; cin>>x1>>y1>>x2>>y2;
            cout<<sumq(x2,y2) - sumq(x1-1,y2) - sumq(x2,y1-1) + sumq(x1-1,y1-1)<<'\n';
        }
    }

    return 0;
}