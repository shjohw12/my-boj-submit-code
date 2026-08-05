#include<iostream>
#include<vector>
#include<algorithm>
#define int long long
#define zmrl(x) (int)((x).size())
#define ahen(x) (x).begin(), (x).end()
using namespace std;
using pii = pair<int, int>;

struct shark {
	int x, y, d;
	bool dead;
};

struct priority {
	int A[5][5];
};

signed main() {
	ios_base::sync_with_stdio(false); cin.tie(NULL);
	int n, m, k; cin >> n >> m >> k;

	pii A[25][25];
	shark S[405];
	priority P[405];

	for (int i = 1; i <= n; i++) {
		for (int j = 1; j <= n; j++) {
			int a; cin >> a;
			S[a].x = i, S[a].y = j;
			A[i][j] = { 0,0 };
		}
	}
	for (int i = 1; i <= m; i++) {
		int a; cin >> a;
		S[i].d = a;
		S[i].dead = false;
		int x = S[i].x, y = S[i].y;
		A[x][y] = { i, k };
	}

	//1 위
	//2 아래
	//3 왼쪽
	//4 오른쪽

	for (int i = 1; i <= m; i++) {
		for (int j = 1; j <= 4; j++) {
			for (int k = 1; k <= 4; k++) {
				int a; cin >> a;
				P[i].A[j][k] = a;
			}
		}
	}

	int T = 0;
	while (++T) {


		/*for (int i = 1; i <= n; i++) {
			for (int j = 1; j <= n; j++) {
				printf("i%lld sec%lld ", A[i][j].first, A[i][j].second);
			}
			putchar('\n');
		}
		putchar('\n');*/


		if (T == 1000) break;
		vector<int> V[25][25];
		for (int i = 1; i <= m; i++) {
			if (S[i].dead) continue;
			int x = S[i].x, y = S[i].y;
			bool flag = false;
			int nx, ny, nnd;
			for (int j = 1; j <= 4 && !flag; j++) {
				
				int nd = P[i].A[S[i].d][j];
				
				//1 위
				//2 아래
				//3 왼쪽
				//4 오른쪽
				if (nd == 1) {
					if (x == 1) continue;
					if (!A[x - 1][y].first) {
						flag = true;
						nx = x - 1, ny = y, nnd = nd;
					}
				}
				else if (nd == 2) {
					if (x == n) continue;
					if (!A[x + 1][y].first) {
						nx = x + 1, ny = y, nnd = nd;
						flag = true;
					}
				}
				else if (nd == 3) {
					if (y == 1) continue;
					if (!A[x][y - 1].first) {
						nx = x, ny = y - 1, nnd = nd;
						flag = true;
					}
				}
				else {
					if (y == n) continue;
					if (!A[x][y + 1].first) {
						nx = x, ny = y + 1, nnd = nd;
						flag = true;
					}
				}
			}

			for (int j = 1; j <= 4 && !flag; j++) {
				int x = S[i].x, y = S[i].y;

				int nd = P[i].A[S[i].d][j];

				//1 위
				//2 아래
				//3 왼쪽
				//4 오른쪽
				if (nd == 1) {
					if (x == 1) continue;
					if (A[x - 1][y].first == i) {
						nx = x - 1, ny = y, nnd = nd;
						flag = true;
					}
				}
				else if (nd == 2) {
					if (x == n) continue;
					if (A[x + 1][y].first == i) {
						nx = x + 1, ny = y, nnd = nd;
						flag = true;
					}
				}
				else if (nd == 3) {
					if (y == 1) continue;
					if (A[x][y - 1].first == i) {
						nx = x, ny = y - 1, nnd = nd;
						flag = true;
					}
				}
				else {
					if (y == n) continue;
					if (A[x][y + 1].first == i) {
						nx = x, ny = y + 1, nnd = nd;
						flag = true;
					}
				}
			}

			S[i].x = nx, S[i].y = ny, S[i].d = nnd;
			V[nx][ny].push_back(i);
		}

		for (int i = 1; i <= n; i++) {
			for (int j = 1; j <= n; j++) {
				sort(ahen(V[i][j]));
				if (zmrl(V[i][j]) >= 2) {
					for (int k = 1; k < zmrl(V[i][j]); k++) {
						S[V[i][j][k]].dead = true;
					}
				}
			}
		}

		for (int i = 1; i <= n; i++) {
			for (int j = 1; j <= n; j++) {
				if (A[i][j].first) {
					if (!--A[i][j].second) A[i][j].first = 0;
				}
			}
		}

		for (int i = 1; i <= n; i++) {
			for (int j = 1; j <= n; j++) {
				if (zmrl(V[i][j])) {
					A[i][j] = { V[i][j][0], k };
				}
			}
		}

		int cnt = 0;
		for (int i = 1; i <= m; i++) {
			if (!S[i].dead) cnt++;
		}
		if (cnt == 1) {
			cout << T << '\n';
			return 0;
		}
	}

	cout << -1 << '\n';
	return 0;
}