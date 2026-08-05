#include<bits/stdc++.h>
using namespace std;

const int dx[] = { -1, 0, 0, 1 };
const int dy[] = { 0, -1, 1, 0 };


int N, M;
char grid[105][105];
int dist[105][105];

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    cin >> N >> M;
    for (int i = 1; i <= N; i++) {
        cin >> (grid[i] + 1);
    }

    memset(dist, -1, sizeof(dist));

    queue<int> que;
    que.push(0);
    dist[1][1] = 0;

    while (!que.empty()) {
        int cur = que.front();
        que.pop();
        int x = cur / M + 1;
        int y = cur % M + 1;

        for (int d = 0; d < 4; d++) {
            int nx = x + dx[d];
            int ny = y + dy[d];
            if (grid[nx][ny] == '1' && dist[nx][ny] == -1) {
                dist[nx][ny] = dist[x][y] + 1;
                int nxt = (nx - 1) * M + (ny - 1);
                que.push(nxt);
            }
        }
    }

    cout << dist[N][M] + 1 << '\n';

    return 0;
}