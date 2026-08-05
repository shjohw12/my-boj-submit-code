#include<bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    vector<int> dx, dy, dz;

    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            for (int k = -1; k <= 1; k++) {
                if (i == 0 && j == 0 && k == 0) {
                    continue;
                }
                dx.push_back(i);
                dy.push_back(j);
                dz.push_back(k);
            }
        }
    }

    assert(dx.size() == 26);


    int R, C, H;

    cin >> R >> C >> H;

    vector<vector<string>> grid(H, vector<string>(R));

    for (int i = 0; i < H; i++) {
        for (int j = 0; j < R; j++) {
            cin >> grid[i][j];
        }
    }

    for (int i = 0; i < H; i++) {
        for (int j = 0; j < R; j++) {
            for (int k = 0; k < C; k++) {

                if (grid[i][j][k] != '.') {
                    cout << grid[i][j][k];
                    continue;
                }

                int cnt = 0;

                for (int d = 0; d < 26; d++) {
                    int nh = i + dx[d];
                    int nr = j + dy[d];
                    int nc = k + dz[d];

                    if (nh >= 0 && nh < H && nr >= 0 && nr < R && nc >= 0 && nc < C && grid[nh][nr][nc] == '*') {
                        ++cnt;
                    }
                }

                cnt %= 10;

                cout << cnt;
            }

            cout << '\n';
        }
    }

    return 0;
}