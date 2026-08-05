#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 1e18;

int n;
pi v[100];
int dp[100][100];

int len(int l, int r) {
	return r - l >= 0 ? r - l : r - l + 100;
}

int solve(int l, int r) {
	if (l == r) {
		return 0;
	}

	int& ret = dp[l][r];
	if (ret != -1) {
		return ret;
	}
	ret = 0;
	for (int i = 0; i < n; i++) {
		int a, b;
		tie(a, b) = v[i];
		if (a == l || a == r || b == l || b == r) {
			continue;
		}
		if (len(l, a) + len(a, r) != len(l, r)) {
			continue;
		}
		if (len(l, b) + len(b, r) != len(l, r)) {
			continue;
		}
		if (len(l, a) > len(l, b)) {
			swap(a, b);
		}
		ret = max(ret, 1 + solve(l, a) + solve(a, b) + solve(b, r));
	}
	return ret;
}


signed main() {
	ios::sync_with_stdio(0);
	cin.tie(0);

	cin >> n;

	for (int i = 0; i < n; i++) {
		cin >> v[i].first >> v[i].second;
		--v[i].first, --v[i].second;
	}

	int res = 0;

	memset(dp, -1, sizeof(dp));

	for (int i = 0; i < n; i++) {
		int a, b;
		tie(a, b) = v[i];
		res = max(res, 1 + solve(a, b) + solve(b, a));
	}
	

	cout << res << '\n';

	return 0;
}