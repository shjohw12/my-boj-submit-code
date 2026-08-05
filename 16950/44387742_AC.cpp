#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 1e18;

signed main() {
	ios::sync_with_stdio(0);
	cin.tie(0);

	int n, m, k; cin >> n >> m >> k;

	array<vector<pi>, 2> edges;

	for (int i = 0; i < m; i++) {
		char c; int a, b; cin >> c >> a >> b;
		--a, --b;
		edges[c == 'B'].emplace_back(a, b);
	}

	vector<int> par(n, -1);

	function<int(int)> Find = [&](int x) {
		if (par[x] == -1) {
			return x;
		}
		par[x] = Find(par[x]);
		return par[x];
	};

	auto Union = [&](int a, int b)->bool {
		a = Find(a);
		b = Find(b);
		if (a != b) {
			par[a] = b;
			return true;
		}
		return false;
	};

	array<int, 2> cnt = { 0,0 };

	vector<int> used(sz(edges[1]));


	for (int i = 0; i < 2; i++) {
		for (int j = 0; j < sz(edges[i]); j++) {
			int a, b;
			tie(a, b) = edges[i][j];
			if (Union(a, b)) {
				if (i == 1) {
					used[j] = 1;
				}
				++cnt[i];
			}
		}
	}

	if (cnt[1] > k || cnt[0] + cnt[1] < n - 1) {
		cout << 0 << '\n';
		return 0;
	}

	fill(all(par), -1);

	int blue = 0;

	for (int j = 0; j < sz(edges[1]); j++) {
		if (used[j] == 1) {
			++blue;
			int a, b;
			tie(a, b) = edges[1][j];
			Union(a, b);
		}
	}

	for (int j = 0; j < sz(edges[1]) && blue < k; j++) {
		if (used[j] == 0) {
			int a, b;
			tie(a, b) = edges[1][j];
			if (Union(a, b)) {
				used[j] = 1;
				++blue;
			}
		}
	}

	if (blue < k) {
		cout << 0 << '\n';
		return 0;
	}

	for (int j = 0; j < sz(edges[1]); j++) {
		if (used[j] == 1) {
			cout << edges[1][j].first + 1 << ' ' << edges[1][j].second + 1 << '\n';
		}
	}

	for (int j = 0; j < sz(edges[0]); j++) {
		int a, b;
		tie(a, b) = edges[0][j];
		if (Union(a, b)) {
			cout << a + 1 << ' ' << b + 1 << '\n';
		}
	}





	return 0;
}