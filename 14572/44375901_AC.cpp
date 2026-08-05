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

	int n, K, D; cin >> n >> K >> D;
	vector<vector<int>> knows(n);
	vector<pi> infos(n);
	for (int i = 0; i < n; i++) {
		int M, d; cin >> M >> d;
		infos[i] = pi(d, i);
		knows[i].resize(M);
		for (auto& x : knows[i]) {
			cin >> x;
		}
	}

	sort(all(infos));

	vector<int> cnt(K + 1);

	int res = 0;

	for (int l = 0, r = -1;; ) {
		while (r < n - 1 && infos[r + 1].first - infos[l].first <= D) {
			++r;
			int who = infos[r].second;
			for (auto x : knows[who]) {
				++cnt[x];
			}
			int oneknow = 0;
			int allknow = 0;
			for (int i = 1; i <= K; i++) {
				if (cnt[i] > 0) {
					++oneknow;
				}
				if (cnt[i] == r - l + 1) {
					++allknow;
				}
			}
			res = max(res, (oneknow - allknow) * (r - l + 1));
		}

		if (l == n - 1) {
			break;
		}

		int who = infos[l].second;
		for (auto x : knows[who]) {
			--cnt[x];
		}

		++l;
	}


	cout << res << '\n';


	return 0;
}