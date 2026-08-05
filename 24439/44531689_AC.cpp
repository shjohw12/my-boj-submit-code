#include<bits/stdc++.h>
//#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
const int inf = 1e18;


vector<array<int, 4>> adj[1010][1010][4];
int dist[1010][1010][4];

const int dx[] = { -1, 1, 0, 0 };
const int dy[] = { 0,0, -1, 1 };


signed main() {
	ios::sync_with_stdio(0);
	cin.tie(0);


	int n, m; cin >> n >> m;
	vector<vector<int>> grid(n, vector<int>(m));

	for (int i = 0; i < n; i++) {
		string s; cin >> s;
		for (int j = 0; j < m; j++) {
			grid[i][j] = s[j] - '0';
		}
	}

	auto valid = [&](int x, int y)->bool {
		return x >= 0 && x < n&& y >= 0 && y < m;
	};

	for (int i = 0; i < n; i++) {
		for (int j = 0; j < m; j++) {
			if (grid[i][j] == 0) {

				for (int d = 0; d < 4; d++) {
					int nx = i + dx[d], ny = j + dy[d];
					if (valid(nx, ny) && grid[nx][ny] == 0) {
						adj[i][j][0].push_back({ nx,ny,0,1 });
					}
				}

				adj[i][j][0].push_back({ i,j,1,0 });
				adj[i][j][0].push_back({ i,j,2,0 });
			}

			// 1,2 에서 3으로 이동
			adj[i][j][1].push_back({ i,j,3,0 });
			adj[i][j][2].push_back({ i,j,3,0 });

			for (int d = 0; d < 2; d++) {
				int nx = i + dx[d], ny = j + dy[d];
				if (valid(nx, ny)) {
					adj[i][j][1].push_back({ nx,ny,1,1 });
				}
			}
			for (int d = 2; d < 4; d++) {
				int nx = i + dx[d], ny = j + dy[d];
				if (valid(nx, ny)) {
					adj[i][j][2].push_back({ nx,ny,2,1 });
				}
			}

			for (int d = 0; d < 4; d++) {
				int nx = i + dx[d], ny = j + dy[d];
				if (valid(nx, ny) && grid[nx][ny] == 0) {
					adj[i][j][3].push_back({ nx,ny,3,1 });
				}
			}



		}
	}

	deque<array<int, 3>> que;
	que.push_back({ 0,0,0 });

	fill(&dist[0][0][0], &dist[0][0][0] + 1010 * 1010 * 4, inf);
	dist[0][0][0] = 0;

	while (sz(que)) {
		int x, y, f;
		x = que[0][0], y = que[0][1], f = que[0][2];
		que.pop_front();

		auto& myadj = adj[x][y][f];

		for (int i = 0; i < sz(myadj); i++) {
			int nx, ny, nf, w;
			nx = myadj[i][0], ny = myadj[i][1], nf = myadj[i][2], w = myadj[i][3];

			if (dist[nx][ny][nf] > dist[x][y][f] + w) {
				dist[nx][ny][nf] = dist[x][y][f] + w;
				if (w == 0) {
					que.push_front({ nx,ny,nf });
				}
				else {
					que.push_back({ nx,ny,nf });
				}
			}
		}
	}

	int res = dist[n - 1][m - 1][3];
	if (res == inf) {
		res = -1;
	}

	cout << res << '\n';






	return 0;
}