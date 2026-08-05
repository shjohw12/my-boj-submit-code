#include<iostream>
#include<algorithm>
#include<vector>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
const int inf = 1e18;

signed main() {
	ios::sync_with_stdio(0);
	cin.tie(0);

	int TC; cin >> TC;
	while (TC--) {
		vector<vector<int>> a(11, vector<int>(11));
		for (auto& x : a) {
			for (auto& y : x) {
				cin >> y;
				if (y == 0) {
					y = -inf;
				}
			}
		}

		vector<int> dp(1 << 11, -inf);
		dp[0] = 0;

		for (int i = 0; i < 11; i++) {
			auto dp_nxt = dp;

			for (int j = 0; j < 11; j++) {

				for (int bit = 0; bit < 1 << 11; bit++) {
					if (!(bit & 1 << j)) {
						dp_nxt[bit | 1 << j] = max(dp_nxt[bit | 1 << j], dp[bit] + a[i][j]);
					}
				}

			}

			swap(dp, dp_nxt);
		}

		cout << dp.back() << '\n';
	}


	return 0;
}