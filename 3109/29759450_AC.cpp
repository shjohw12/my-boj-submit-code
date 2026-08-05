#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

int n,m;
char A[10010][505];
bool vis[10010][505];
int res = 0;

bool dfs(int x, int y) {
    vis[x][y] = 1;
    if (y == m) {
        ++res;
        return 1;
    }
    if (A[x-1][y+1] == '.' && !vis[x-1][y+1]) {
        if (dfs(x-1, y+1)) return 1;
    }
    if (A[x][y+1] == '.' && !vis[x][y+1]) {
        if (dfs(x, y+1)) return 1;
    }
    if (A[x+1][y+1] == '.' && !vis[x+1][y+1]) {
        if (dfs(x+1, y+1)) return 1;
    }
    return 0;
}

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    cin>>n>>m;
    for (int i=1; i<=n; i++) cin>>(A[i]+1);

    for (int i=1; i<=n; i++) {
        dfs(i, 1);
    }

    cout<<res<<'\n';

    return 0;
}