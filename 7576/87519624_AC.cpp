#include<bits/stdc++.h>
using namespace std;

int grid[1010][1010];
bool vis[1010][1010];
int lv[1010][1010];

const int dx[]  = {0,0,1,-1};
const int dy[]  = {1,-1,0,0};

int main() {
    int m,n; cin>>m>>n;

    for (int i=1; i<=n; i++) {
        for (int j=1; j<=m; j++) {
            cin>>grid[i][j];
        }
    }

    queue<pair<int,int>> q;

 for (int i=1; i<=n; i++) {
        for (int j=1; j<=m; j++) {
            if (grid[i][j] == 1) {
                q.push({i,j});
            }
        }
    }

    int res = 0;

    while (!q.empty()) {
        auto cur = q.front();
        q.pop();

        int x = cur.first;
        int y = cur.second;

        for (int d=0; d<4; d++) {
            int nx = x + dx[d];
            int ny = y + dy[d];

            if (nx >= 1 && ny >= 1 && nx <= n && ny <= m) {
                if (grid[nx][ny] == 0 && !vis[nx][ny]) {
                    lv[nx][ny] = lv[x][y] + 1;
                    res = max(res, lv[nx][ny]);
                    vis[nx][ny] = true;
                    q.push({nx,ny});
                }
            }
        }

    }

    for (int i=1; i<=n; i++) {
        for (int j=1; j<=m; j++) {
            if (grid[i][j] == 0 && !vis[i][j]) {
                cout<<-1;
                return 0;
            }
        }
    }

    cout<<res;

    return 0;
}