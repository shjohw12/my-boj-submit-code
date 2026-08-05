#include<iostream>
#include<queue>
#include<cstring>
#include<algorithm>
#define int long long
#define zmrl(x) (int)((x).size())
#define ahen(x) (x).begin(), (x).end()
using namespace std;
using pii = pair<int, int>;
using pp = pair<pii, int>;

int A[25][25];

signed main() {
	ios_base::sync_with_stdio(false); cin.tie(NULL);
	int n, m, k; cin >> n >> m >> k;
	for (int i = 1; i <= n; i++) {
		for (int j = 1; j <= n; j++) {
			int a; cin >> a;
			if (!a) A[i][j] = -1;
		}
	}
	int curr, curc; cin >> curr >> curc;
	
	pii dest[405];

	for (int i = 1; i <= m; i++) {
		int a, b, c, d; cin >> a >> b >> c >> d;
		A[a][b] = i;
		dest[i] = { c,d };
	}

	while (1) {
		queue<pp> q1, q2;
		q1.push({ {curr, curc}, 0 });
		bool flag = false;


		vector<pp> idx;
		int dd;
		bool visited[25][25];
		memset(visited, false, sizeof(visited));
		visited[curr][curc] = true;
		while (zmrl(q1)) {
			pp curp = q1.front(); q1.pop();
			int r = curp.first.first, c = curp.first.second, d = curp.second;
			if (flag && d > dd) break;
			if (A[r][c] > 0) {
				flag = true;
				idx.push_back({ {r,c},A[r][c] });
				dd = d;
			}
			else {
				if (flag) continue;
				if (A[r - 1][c] && !visited[r-1][c]) {
					visited[r - 1][c] = true;
					q1.push({ {r - 1,c},d + 1 });
				}
				if (A[r][c - 1] && !visited[r][c-1]) {
					visited[r][c-1] = true;
					q1.push({ {r,c - 1},d + 1 });
				}
				if (A[r][c + 1] && !visited[r][c+1]) {
					visited[r][c+1] = true;
					q1.push({ {r,c + 1},d + 1 });
				}
				if (A[r + 1][c] && !visited[r+1][c]) {
					visited[r+1][c] = true;
					q1.push({ {r + 1, c},d + 1 });
				}
			}
		}
		if (!flag || k < dd) {
			cout << -1 << '\n';
			return 0;
		}

		k -= dd;
		
		dd = 0;

		sort(ahen(idx));
		
		int rr = idx[0].first.first, cc = idx[0].first.second;
		A[rr][cc] = -1;

		int destr = dest[idx[0].second].first, destc = dest[idx[0].second].second;
		
		q2.push({ {rr,cc}, 0 });
		memset(visited, false, sizeof(visited));
		visited[rr][cc] = true;
		flag = false;
		while (zmrl(q2)) {
			pp curp = q2.front(); q2.pop();
			if (flag) break;
			int r = curp.first.first, c = curp.first.second, d = curp.second;
			if (r == destr && c == destc) {
				dd = d;
				flag = true;
			}
			else {
				if (A[r - 1][c] && !visited[r - 1][c]) {
					visited[r - 1][c] = true;
					q2.push({ {r - 1,c},d + 1 });
				}
				if (A[r][c - 1] && !visited[r][c - 1]) {
					visited[r][c - 1] = true;
					q2.push({ {r,c - 1},d + 1 });
				}
				if (A[r][c + 1] && !visited[r][c + 1]) {
					visited[r][c + 1] = true;
					q2.push({ {r,c + 1},d + 1 });
				}
				if (A[r + 1][c] && !visited[r + 1][c]) {
					visited[r + 1][c] = true;
					q2.push({ {r + 1, c},d + 1 });
				}
			}
		}

		if (!flag || k < dd) {
			cout << -1 << '\n';
			return 0;
		}
		k += dd;
		curr = destr, curc = destc;

		int cnt = 0;
		for (int i = 1; i <= n; i++) {
			for (int j = 1; j <= n; j++) {
				if (A[i][j] > 0) cnt++;
			}
		}
		if (!cnt) {
			cout << k << '\n';
			return 0;
		}

	}

	return 0;
}