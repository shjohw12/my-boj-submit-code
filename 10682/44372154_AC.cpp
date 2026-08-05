#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 1e18;

int par[100100];

int Find(int x) {
	if (par[x] == -1) {
		return x;
	}
	par[x] = Find(par[x]);
	return par[x];
}

void Union(int x, int y) {
	x = Find(x), y = Find(y);
	if (x != y) {
		par[x] = y;
	}
}

bool vis[100100];

int pw[100100];

const int mod = int(1e9) + 7;

signed main() {
	ios::sync_with_stdio(0);
	cin.tie(0);

	pw[0] = 1;
	for (int i = 1; i < 100100; i++) {
		pw[i] = pw[i - 1] * 2 % mod;
	}

	while (1) {
		int n, m; cin >> n >> m;
		if (n == 0) {
			break;
		}
		memset(par, -1, sizeof(par));
		memset(vis, 0, sizeof(vis));
		while (m--) {
			int a, b; cin >> a >> b;
			--a, --b;
			Union(a, b);
		}

		int cc = 0;

		for (int i = 0; i < n; i++) {
			int f = Find(i);
			if (vis[f] == false) {
				vis[f] = true;
				++cc;
			}
		}

		int res = pw[cc];
		if (cc != n) {
			++res;
			res %= mod;
		}



		cout << res << '\n';
	}


	return 0;
}