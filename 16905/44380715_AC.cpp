#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 1e18;

const array<int, 2> Z = { 0, 0 };

struct trie {
	vector<array<int, 2>> chd;

	void init() {
		chd.push_back(Z);
	}

	void add(int x) {
		int cur = 0;
		for (int i = 28; i >= 0; i--) {
			int nxt = x >> i & 1;
			if (chd[cur][nxt] == 0) {
				chd[cur][nxt] = sz(chd);
				chd.push_back(Z);
			}
			cur = chd[cur][nxt];
		}
	}

	int solve(int x) {
		int cur = 0;
		int ret = 0;
		for (int i = 28; i >= 0; i--) {
			int nxt = x >> i & 1;
			if (chd[cur][nxt ^ 1] != 0) {
				ret |= 1 << i;
				cur = chd[cur][nxt ^ 1];
			}
			else {
				cur = chd[cur][nxt];
			}
		}
		return ret;
	}
} trie;


signed main() {
	ios::sync_with_stdio(0);
	cin.tie(0);

	int n, m; cin >> n >> m;

	vector<int> v(n + 1), u(m + 1);

	for (int i = 1; i <= n; i++) {
		cin >> v[i];
		v[i] ^= v[i - 1];
	}

	for (int i = 1; i <= m; i++) {
		cin >> u[i];
		u[i] ^= u[i - 1];
	}

	int res = 0;

	trie.init();

	for (int i = 1; i <= n; i++) {
		for (int j = i; j >= 1; j--) {
			if ((i-j + 1) % 2 == 0) {
				res = max(res, v[i] ^ v[j - 1]);
			}
			else {
				trie.add(v[i] ^ v[j - 1]);
			}
		}
	}

	for (int i = 1; i <= m; i++) {
		for (int j = i; j >= 1; j--) {
			if ((i - j + 1) % 2 == 0) {
				res = max(res, u[i] ^ u[j - 1]);
			}
			else {
				res = max(res, trie.solve(u[i] ^ u[j - 1]));
			}
		}
	}



	cout << res << '\n';


	return 0;
}