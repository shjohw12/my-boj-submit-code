#include<bits/stdc++.h>
using namespace std;
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;
const int dx[] = {-1, 0, 0, 1};
const int dy[] = {0, -1, 1, 0};


int n;
int A[1010][1010];
bool vis[1010][1010];


bool dfs(int x, int y, int h) {
    if (x == n && y == n) return 1;
    vis[x][y] = 1;

    for (int k=0; k<4; k++) {
        int nx = x + dx[k], ny = y + dy[k];
        if (nx < 1 || nx > n || ny < 1 || ny > n || vis[nx][ny] || abs(A[nx][ny] - A[x][y]) > h) continue;
        if (dfs(nx, ny, h)) return 1;
    }

    return 0;
}


signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    cin>>n;
    for (int i=1; i<=n; i++) {
        for (int j=1; j<=n; j++) cin>>A[i][j];
    }

    int here = -1;

    for (int le=0,ri=1e9; le<=ri;) {
        int mid = (le+ri) / 2;
        memset(vis, 0, sizeof(vis));
        if (dfs(1,1,mid)) {
            here = mid;
            ri = mid - 1;
        }
        else {
            le = mid + 1;
        }
    }

    assert(~here);

    cout<<here<<'\n';


    return 0;
}