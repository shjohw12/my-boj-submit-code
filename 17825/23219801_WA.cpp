#include<iostream>
#define int long long
#define zmrl(x) (int)((x).size())
#define ahen(x) (x).begin(), (x).end()
#define pb push_back
using namespace std;
using pii = pair<int, int>;
const int minf = -1e9;

int score[40];
pii nxt[40];
int mov[15];

int f(int a1, int a2, int a3, int a4, int idx) {
	if (idx == 11) return 0;
	int cur = mov[idx];
	int ret = 0;
	bool flag = false;
	if (a1 != 32) {
		int tmp = cur - 1;
		int n1 = nxt[a1].second;
		while (n1 != 32 && tmp) {
			tmp--;
			n1 = nxt[n1].first;
		}
		if (n1 == 32 || (n1 != a2 && n1 != a3 && n1 != a4)) {
			flag = true;
			ret = f(n1, a2, a3, a4, idx + 1) + score[n1];
		}
	}
	if (a2 != 32) {
		int tmp = cur - 1;
		int n2 = nxt[a2].second;
		while (n2 != 32 && tmp) {
			tmp--;
			n2 = nxt[n2].first;
		}
		if (n2 == 32 || (n2 != a1 && n2 != a3 && n2 != a4)) {
			flag = true;
			ret = max(ret, f(a1, n2, a3, a4, idx + 1) + score[n2]);
		}
	}
	if (a3 != 32) {
		int tmp = cur - 1;
		int n3 = nxt[a3].second;
		while (n3 != 32 && tmp) {
			tmp--;
			n3 = nxt[n3].first;
		}
		if (n3 == 32 || (n3 != a1 && n3 != a2 && n3 != a4)) {
			flag = true;
			ret = max(ret, f(a1, a2, n3, a4, idx + 1) + score[n3]);
		}
	}
	if (a4 != 32) {
		int tmp = cur - 1;
		int n4 = nxt[a4].second;
		while (n4 != 32 && tmp) {
			tmp--;
			n4 = nxt[n4].first;
		}
		if (n4 == 32 || (n4 != a1 && n4 != a2 && n4 != a3)) {
			flag = true;
			ret = max(ret, f(a1, a2, a3, n4, idx + 1) + score[n4]);
		}
	}
	return flag ? ret : minf;
}

signed main() {
	for (int i = 1; i <= 10; i++) cin >> mov[i];
	for (int i = 0; i <= 20; i++) {
		score[i] = 2 * i;
		nxt[i] = { i + 1, i + 1 };
	}
	nxt[20] = { 32, 32 };
	nxt[5].second = 21;
	nxt[10].second = 25;
	nxt[15].second = 27;
	score[21] = 13;
	score[22] = 16;
	score[23] = 19;
	score[24] = 25;
	score[25] = 22;
	score[26] = 24;
	score[27] = 28;
	score[28] = 27;
	score[29] = 26;
	score[30] = 30;
	score[31] = 35;
	nxt[21] = { 22, 22 };
	nxt[22] = { 23, 23 };
	nxt[23] = { 24, 24 };
	nxt[25] = { 26, 26 };
	nxt[27] = { 28, 28 };
	nxt[28] = { 29, 29 };
	nxt[29] = { 24, 24 };
	nxt[24] = { 30, 30 };
	nxt[30] = { 31, 31 };
	nxt[31] = { 20, 20 };
	cout << f(0, 0, 0, 0, 1) << '\n';
	return 0;
}