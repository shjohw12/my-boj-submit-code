#include<bits/stdc++.h>
using namespace std;

const int dx[] = { -1,0,0,1 };
const int dy[] = { 0,-1,1,0 };

int grid[1010][1010];

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    int m, n; cin >> m >> n;
    memset(grid, -1, sizeof(grid));

    vector<pair<int, int>> que;
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            cin >> grid[i][j];
            if (grid[i][j] == 1) {
                que.emplace_back(i, j);
            }
        }
    }

    int res = -1;

    for (int lv = 0; int(que.size()); lv++) {
        res = lv;
        vector<pair<int, int>> que_nxt;

        for (int top = 0; top < int(que.size()); top++) {
            auto [x, y] = que[top];
            for (int d = 0; d < 4; d++) {
                int nx = x + dx[d], ny = y + dy[d];
                if (grid[nx][ny] == 0) {
                    grid[nx][ny] = 1;
                    que_nxt.emplace_back(nx, ny);
                }
            }
        }

        swap(que, que_nxt);
    }

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            if (grid[i][j] == 0) {
                res = -1;
                break;
            }
        }
    }


    cout << res << '\n';




    return 0;
}