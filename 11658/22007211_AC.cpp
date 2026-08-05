#include <bits/stdc++.h>
#define int long long
#define pb push_back
#define fi first
#define se second
using namespace std;
using pii = pair <int, int>;
const int N = 1050;

int n, A[N][N], tree[N][N];

int solve(int i, int j) {
    int ret = 0;
    for (; i>0; i-=(i&-i)) {
        int y = j;
        for (; y>0; y-=(y&-y)) {
            ret += tree[i][y];
        }
    }
    return ret;
}

void update(int i, int j, int val) {
    for (; i<=n; i+=(i&-i)) {
        int y = j;
        for (; y<=n; y+=(y&-y)) {
            tree[i][y] += val;
        }
    }
}

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int m; cin>>n>>m;
    for (int i=1; i<=n; i++) {
        for (int j=1; j<=n; j++) {
            cin>>A[i][j];
            update(i, j, A[i][j]);
        }
    }
    while (m--) {
        int w; cin>>w;
        if (!w) {
            int x,y,c; cin>>x>>y>>c;
            update(x, y, c-A[x][y]);
            A[x][y] = c;
            continue;
        }
        int x1,y1,x2,y2;
        cin>>x1>>y1>>x2>>y2;
        if (x1 > x2) swap(x1, x2);
        if (y1 > y2) swap(y1, y2);
        cout << solve(x2, y2) - solve(x2, y1-1) - solve(x1-1, y2) + solve(x1-1, y1-1) << '\n';
    }
    return 0;
}