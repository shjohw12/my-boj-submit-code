#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
#define x first
#define y second
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;
const int dx[] = {-1, 0, 0, 1};
const int dy[] = {0, -1, 1, 0};


char A[605][605];
bool vis[605][605];
int res;

void dfs(int x, int y) {
    vis[x][y] = 1;
    if (A[x][y] == 'P') ++res;
    for (int k=0; k<4; k++) {
        int xx = x+dx[k], yy = y+dy[k];
        if (!vis[xx][yy] && (A[xx][yy] == 'O' || A[xx][yy] == 'P')) dfs(xx,yy);
    }
}


signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n,m; cin>>n>>m;
    for (int i=1; i<=n; i++) cin>>(A[i]+1);

    for (int i=1; i<=n; i++) {
        for (int j=1; j<=m; j++) {
            if (A[i][j] == 'I') {
                dfs(i,j);
                if (res == 0) cout<<"TT"<<'\n';
                else cout<<res<<'\n';
            }
        }
    }

    return 0;
}