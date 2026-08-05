#include<iostream>
#include<vector>
#include<map>
#define int long long
#define zmrl(x) (int)((x).size())
#define ahen(x) (x).begin(), (x).end()
#define pb push_back
#define fi first
#define se second
using namespace std;
using pii = pair<int, int>;
using pp = pair<pii, int>;


int blue[4][6], green[6][4];
map<int, pp> bluemap, greenmap;


signed main() {
	ios_base::sync_with_stdio(false); cin.tie(NULL);
	int n; cin >> n;

	int score = 0;
	for (int T = 1; T <= n; T++) {


		int t, x, y; cin >> t >> x >> y;
		if (t == 1) {
			blue[x][1] = T;
			bluemap[T] = { {x,1},1 };
		}
		else if (t == 2) {
			blue[x][0] = blue[x][1] = T;
			bluemap[T] = { {x,1},2 };
		}
		else {
			blue[x][1] = blue[x + 1][1] = T;
			bluemap[T] = { {x,1},3 };
		}

		while (1) {
			pp cur = bluemap[T];
			int r = cur.first.first, c = cur.first.second;

			/*if (T == 4) {
				printf("4444\n");
				for (int ii = 0; ii < 4; ii++) {
					for (int jj = 0; jj <= 5; jj++) printf("%lld ", blue[ii][jj]);
					putchar('\n');
				}
				putchar('\n');
			}*/

			/*if (T == 5) {
				printf("xxxxx\n");
				for (int ii = 0; ii < 4; ii++) {
					for (int jj = 0; jj <= 5; jj++) printf("%lld ", blue[ii][jj]);
					putchar('\n');
				}
				putchar('\n');
			}*/
			



			if (c == 5 || blue[r][c + 1] || (t == 3 && blue[r + 1][c + 1])) break;
			bluemap[T].first.second++;
			
			blue[r][c + 1] = T;
			if (t == 3) {
				blue[r + 1][c + 1] = T;
				blue[r + 1][c] = 0;
			}
			if (t == 1 || t == 3) blue[r][c] = 0;
			if (t == 2) blue[r][c - 1] = 0;
		}

		bool flag = false;
		for (int i = 0; i < 4; i++) {
			if (blue[i][1]) {
				flag = true;
				break;
			}
		}

		if (flag) {
			for (int i = 0; i < 4; i++) {
				if (blue[i][5]) {
					int idx = blue[i][5];
					blue[i][5] = 0;
					pp cur = bluemap[idx];
					if (cur.second == 1) {
						bluemap.erase(idx);
					}
					else if (cur.second == 2) {
						bluemap[idx].second = 1;
						bluemap[idx].first.second--;
					}
					else {
						bluemap.erase(idx);
						blue[i + 1][5] = 0;
					}
				}
			}
		}



		flag = false;
		for (int i = 0; i < 4; i++) {
			if (blue[i][0]) {
				flag = true;
				break;
			}
		}

		if (flag) {
			for (int i = 0; i < 4; i++) {
				if (blue[i][4]) {
					int idx = blue[i][4];
					blue[i][4] = 0;
					pp cur = bluemap[idx];
					if (cur.second == 1) {
						bluemap.erase(idx);
					}
					else if (cur.second == 2) {
						bluemap[idx].second = 1;
						bluemap[idx].first.second--;
					}
					else {
						bluemap.erase(idx);
						blue[i + 1][4] = 0;
					}
				}
			}
		}

		/*if (T == 5) {
			printf("xxxxx\n");
			for (int ii = 0; ii < 4; ii++) {
				for (int jj = 0; jj <= 5; jj++) printf("%lld ", blue[ii][jj]);
				putchar('\n');
			}
			putchar('\n');
			printf("xxxxx\n");
			for (int ii = 0; ii <= 5; ii++) {
				for (int jj = 0; jj < 4; jj++) printf("%lld ", green[ii][jj]);
				putchar('\n');
			}
			putchar('\n');
		}*/

		
		



		/*if (T == 4) {
			printf("4444\n");
			for (int ii = 0; ii < 4; ii++) {
				for (int jj = 0; jj <= 5; jj++) printf("%lld ", blue[ii][jj]);
				putchar('\n');
			}
			putchar('\n');
		}*/


		while (1) {
			flag = false;


			/*if (T == 5) {
				printf("xxxxx\n");
				for (int ii = 0; ii < 4; ii++) {
					for (int jj = 0; jj <= 5; jj++) printf("%lld ", blue[ii][jj]);
					putchar('\n');
				}
				putchar('\n');
				printf("xxxxx\n");
				for (int ii = 0; ii <= 5; ii++) {
					for (int jj = 0; jj < 4; jj++) printf("%lld ", green[ii][jj]);
					putchar('\n');
				}
				putchar('\n');
			}*/
			
			for (auto& cur : bluemap) {
				while (1) {
					/*if (T == 5) {
						printf("xxxxx\n");
						for (int ii = 0; ii < 4; ii++) {
							for (int jj = 0; jj <= 5; jj++) printf("%lld ", blue[ii][jj]);
							putchar('\n');
						}
						putchar('\n');
						printf("xxxxx\n");
						for (int ii = 0; ii <= 5; ii++) {
							for (int jj = 0; jj < 4; jj++) printf("%lld ", green[ii][jj]);
							putchar('\n');
						}
						putchar('\n');
						printf("%lld %lld %lld %lld\n", cur.first, cur.second.first.first, cur.second.first.second, cur.second.second);
					}*/
					int r = cur.second.first.first, c = cur.second.first.second;
					if (c == 5 || blue[r][c + 1] || (cur.second.second == 3 && blue[r + 1][c + 1])) break;
					flag = true;
					cur.second.first.second++;

					blue[r][c + 1] = cur.first;
					if (cur.second.second == 3) {
						blue[r + 1][c + 1] = cur.first;
						blue[r + 1][c] = 0;
						blue[r][c] = 0;
					}
					if (cur.second.second == 1) blue[r][c] = 0;
					if (cur.second.second == 2) blue[r][c - 1] = 0;
				}
			}

			for (int j = 2; j <= 5; j++) {
				int cnt = 0;
				for (int i = 0; i < 4; i++) {
					if (blue[i][j]) cnt++;
				}

				if (cnt == 4) {
					flag = true;
					score++;


					for (int i = 0; i < 4; i++) {
						if (blue[i][j]) {
							int idx = blue[i][j];
							blue[i][j] = 0;
							pp cur = bluemap[idx];
							if (cur.second == 1) {
								bluemap.erase(idx);
							}
							else if (cur.second == 2) {
								bluemap[idx].second = 1;
								bluemap[idx].first.second--;
							}
							else {
								bluemap.erase(idx);
								blue[i + 1][j] = 0;
							}
						}
					}

				}
			}

			if (!flag) break;
		}


		/*if (T == 4) {
			printf("4444\n");
			for (int ii = 0; ii < 4; ii++) {
				for (int jj = 0; jj <= 5; jj++) printf("%lld ", blue[ii][jj]);
				putchar('\n');
			}
			putchar('\n');
		}*/



		// green

		/*printf("xxxxx\n");
		for (int ii = 0; ii <= 5; ii++) {
			for (int jj = 0; jj < 4; jj++) printf("%lld ", green[ii][jj]);
			putchar('\n');
		}
		putchar('\n');*/
		

		if (t == 1) {
			green[1][y] = T;
			greenmap[T] = { {1,y},1 };
		}
		else if (t == 2) {
			green[1][y] = green[1][y + 1] = T;
			greenmap[T] = { {1,y},2 };
		}
		else {
			green[0][y] = green[1][y] = T;
			greenmap[T] = { {1,y},3 };
		}

		while (1) {

			
			pp cur = greenmap[T];
			int r = cur.first.first, c = cur.first.second;
			if (r == 5 || green[r+1][c] || (t == 2 && green[r + 1][c + 1])) break;
			greenmap[T].first.first++;


			green[r + 1][c] = T;


			if (t == 2) {
				green[r + 1][c + 1] = T;
				green[r][c + 1] = 0;
			}
			if (t == 1 || t == 2) green[r][c] = 0;
			if (t == 3) green[r - 1][c] = 0;
		}


		
		/*printf("xxxxx\n");
		for (int ii = 0; ii <= 5; ii++) {
			for (int jj = 0; jj < 4; jj++) printf("%lld ", green[ii][jj]);
			putchar('\n');
		}
		putchar('\n');*/
		

		flag = false;
		for (int i = 0; i < 4; i++) {
			if (green[1][i]) {
				flag = true;
				break;
			}
		}

		if (flag) {
			for (int i = 0; i < 4; i++) {
				if (green[5][i]) {
					int idx = green[5][i];
					green[5][i] = 0;
					pp cur = greenmap[idx];
					if (cur.second == 1) {
						greenmap.erase(idx);
					}
					else if (cur.second == 2) {
						greenmap.erase(idx);
						green[5][i + 1] = 0;
					}
					else {
						greenmap[idx].second = 1;
						greenmap[idx].first.first--;
					}
				}
			}
		}



		flag = false;
		for (int i = 0; i < 4; i++) {
			if (green[0][i]) {
				flag = true;
				break;
			}
		}

		if (flag) {
			for (int i = 0; i < 4; i++) {
				if (green[4][i]) {
					int idx = green[4][i];
					green[4][i] = 0;
					pp cur = greenmap[idx];
					if (cur.second == 1) {
						greenmap.erase(idx);
					}
					else if (cur.second == 2) {
						greenmap.erase(idx);
						green[4][i + 1] = 0;
					}
					else {
						greenmap[idx].second = 1;
						greenmap[idx].first.first--;
					}
				}
			}
		}

		/*if (T == 5) {
			printf("55555\n");
			for (int ii = 2; ii <= 5; ii++) {
				for (int jj = 0; jj < 4; jj++) printf("%lld ", green[ii][jj]);
				putchar('\n');
			}
			putchar('\n');
		}*/


		while (1) {
			flag = false;

			for (auto& cur : greenmap) {

				while (1) {
					int r = cur.second.first.first, c = cur.second.first.second;
					/*if (T == 3) {
						printf("idx%lld rrr%lld ccc%lld\n", cur.second.second, cur.second.first.first, cur.second.first.second);
					}*/
					if (r == 5 || green[r + 1][c] || (cur.second.second == 2 && green[r + 1][c + 1])) break;
					flag = true;
					cur.second.first.first++;

					green[r + 1][c] = cur.first;


					if (cur.second.second == 2) {
						green[r + 1][c + 1] = cur.first;
						green[r][c + 1] = 0;
						green[r][c] = 0;
					}
					if (cur.second.second==1) green[r][c] = 0;
					if (cur.second.second == 3) green[r - 1][c] = 0;
				}

			}


			for (int j = 2; j <= 5; j++) {
				int cnt = 0;
				for (int i = 0; i < 4; i++) {
					if (green[j][i]) cnt++;
				}

				if (cnt == 4) {
					flag = true;
					score++;

					for (int i = 0; i < 4; i++) {
						if (green[j][i]) {
							int idx = green[j][i];
							green[j][i] = 0;
							pp cur = greenmap[idx];
							if (cur.second == 1) {
								greenmap.erase(idx);
							}
							else if (cur.second == 2) {
								greenmap.erase(idx);
								green[j][i + 1] = 0;
							}
							else {
								greenmap[idx].second = 1;
								greenmap[idx].first.first--;
							}
						}
					}

				}
			}


			if (!flag) break;
		}


		/*printf("%lld%lld%lld\n", T, T, T);
		for (int ii = 0; ii < 4; ii++) {
			for (int jj = 0; jj <= 5; jj++) printf("%lld ", blue[ii][jj]);
			putchar('\n');
		}
		putchar('\n');

		for (int ii = 0; ii <= 5; ii++) {
			for (int jj = 0; jj < 4; jj++) printf("%lld ", green[ii][jj]);
			putchar('\n');
		}
		putchar('\n');*/

	}

	int cnt = 0;

	for (int i = 0; i < 4; i++) {
		for (int j = 2; j <= 5; j++) {
			if (blue[i][j]) cnt++;
			if (green[j][i]) cnt++;
		}
	}


	cout << score << '\n' << cnt << '\n';

	return 0;
}