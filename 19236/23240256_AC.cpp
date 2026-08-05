#include<iostream>
#include<vector>
#include<algorithm>
#define int long long
#define zmrl(x) (int)((x).size())
#define ahen(x) (x).begin(), (x).end()
#define pb push_back
using namespace std;
using pii = pair<int, int>;

int f(int r, int c, int dir, vector<vector<pii> > v) {

	v[r][c].first = 0;


	/*for (int i = 0; i < 4; i++) {
		for (int j = 0; j < 4; j++) printf("%lld ", v[i][j].first);
		putchar('\n');
	}
	putchar('\n');*/


	for (int k = 1; k <= 16; k++) {
		bool fin = false;
		for (int i = 0; i < 4; i++) {
			for (int j = 0; j < 4; j++) {
				if (v[i][j].first == k) {
					fin = true;
					int cnt = 8;
					while (cnt--) {
						bool flag = false;
						int curd = v[i][j].second;
						//1 위
						//2 왼위
						//3 왼
						//4 왼아래
						//5 아래
						//6 오른아래
						//7 오른
						//8 오른위
						if (curd == 1) {
							if (i > 0 && !(i - 1 == r && j == c)) {
								flag = true;
								swap(v[i][j], v[i - 1][j]);
							}
						}
						else if (curd == 2) {
							if (i > 0 && j > 0 && !(i - 1 == r && j - 1 == c)) {
								flag = true;
								swap(v[i][j], v[i - 1][j - 1]);
							}
						}
						else if (curd == 3) {
							if (j > 0 && !(i == r && j - 1 == c)) {
								flag = true;
								swap(v[i][j], v[i][j - 1]);
							}
						}
						else if (curd == 4) {
							if (i < 3 && j>0 && !(i + 1 == r && j - 1 == c)) {
								flag = true;
								swap(v[i][j], v[i + 1][j - 1]);
							}
						}
						else if (curd == 5) {
							if (i < 3 && !(i + 1 == r && j == c)) {
								flag = true;
								swap(v[i][j], v[i + 1][j]);
							}
						}
						else if (curd == 6) {
							if (i < 3 && j < 3 && !(i + 1 == r && j + 1 == c)) {
								flag = true;
								swap(v[i][j], v[i + 1][j + 1]);
							}
						}
						else if (curd == 7) {
							if (j < 3 && !(i == r && j + 1 == c)) {
								flag = true;
								swap(v[i][j], v[i][j + 1]);
							}
						}
						else {
							if (i > 0 && j < 3 && !(i - 1 == r && j + 1 == c)) {
								flag = true;
								swap(v[i][j], v[i - 1][j + 1]);
							}
						}
						if (flag) break;
						if (++v[i][j].second == 9) v[i][j].second = 1;
					}
				}
				if (fin) break;
			}
			if (fin) break;
		}

		/*printf("k%lld\n", k);

		for (int i = 0; i < 4; i++) {
			for (int j = 0; j < 4; j++) printf("%lld ", v[i][j].first);
			putchar('\n');
		}
		putchar('\n');*/


	}

	/*for (int i = 0; i < 4; i++) {
		for (int j = 0; j < 4; j++) printf("%lld ", v[i][j].first);
		putchar('\n');
	}
	putchar('\n');

	printf("r%lld c%lld dir%lld\n", r, c, dir);*/

	//1 위
	//2 왼위
	//3 왼
	//4 왼아래
	//5 아래
	//6 오른아래
	//7 오른
	//8 오른위
	int ret = 0;
	if (dir == 1) {
		for (int i = 1; i <= 3; i++) {
			if (r - i < 0) break;
			if (v[r - i][c].first) {
				ret = max(ret, v[r - i][c].first + f(r - i, c, v[r - i][c].second, v));
			}
		}
	}
	else if (dir == 2) {
		for (int i = 1; i <= 3; i++) {
			if (r - i <0 || c - i <0) break;
			if (v[r - i][c - i].first) {
				ret = max(ret, v[r - i][c - i].first + f(r - i, c - i, v[r - i][c - i].second, v));
			}
		}
	}
	else if (dir == 3) {
		for (int i = 1; i <= 3; i++) {
			if (c - i <0) break;
			if (v[r][c - i].first) {
				ret = max(ret, v[r][c - i].first + f(r, c - i, v[r][c - i].second, v));
			}
		}
	}
	else if (dir == 4) {
		for (int i = 1; i <= 3; i++) {
			if (r+i == 4 || c-i <0) break;
			if (v[r + i][c - i].first) {
				ret = max(ret, v[r + i][c - i].first + f(r + i, c - i, v[r + i][c - i].second, v));
			}
		}
	}
	else if (dir == 5) {
		for (int i = 1; i <= 3; i++) {
			if (r + i == 4) break;
			if (v[r + i][c].first) {
				ret = max(ret, v[r + i][c].first + f(r + i, c, v[r + i][c].second, v));
			}
		}
	}
	else if (dir == 6) {
		for (int i = 1; i <= 3; i++) {
			if (r + i == 4 || c + i == 4) break;
			if (v[r + i][c + i].first) {
				ret = max(ret, v[r + i][c + i].first + f(r + i, c + i, v[r + i][c + i].second, v));
			}
		}
	}
	else if (dir == 7) {
		for (int i = 1; i <= 3; i++) {
			if (c + i == 4) break;
			if (v[r][c + i].first) {
				ret = max(ret, v[r][c + i].first + f(r, c + i, v[r][c + i].second, v));
			}
		}
	}
	else {
		for (int i = 1; i <= 3; i++) {
			if (r - i <0 || c + i == 4) break;
			if (v[r - i][c + i].first) {
				ret = max(ret, v[r - i][c + i].first + f(r - i, c + i, v[r - i][c + i].second, v));
			}
		}
	}

	return ret;
}


signed main() {
	ios_base::sync_with_stdio(false); cin.tie(NULL);
	vector<vector<pii> > v(4, vector<pii>(4));
	for (int i = 0; i < 4; i++) {
		for (int j = 0; j < 4; j++) {
			cin >> v[i][j].first >> v[i][j].second;
		}
	}
	cout << v[0][0].first + f(0, 0, v[0][0].second, v) << '\n';
	return 0;
}