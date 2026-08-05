#include<iostream>
#include<algorithm>
#include<functional>
#include<vector>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 1e18;

int n;
int A[2020];
int v[2020]; // sorted
int dp[2020][2020];

int solve() {
	dp[0][0] = abs(v[0] - A[0]);
	for (int j = 1; j < n; j++) {
		dp[0][j] = min(dp[0][j - 1], abs(v[j] - A[0]));
	}

	for (int i = 1; i < n; i++) {
		dp[i][0] = dp[i - 1][0] + abs(v[0] - A[i]);
		for (int j = 1; j < n; j++) {
			dp[i][j] = min(dp[i][j - 1], dp[i - 1][j] + abs(v[j] - A[i]));
		}
	}

	return dp[n - 1][n - 1];
}

signed main() {
	ios::sync_with_stdio(0);
	cin.tie(0);

	cin >> n;
	for (int i = 0; i < n; i++) {
		cin >> A[i];
		v[i] = A[i];
	}

	sort(v, v + n);

	int res = solve();
	reverse(A, A + n);
	res = min(res, solve());

	cout << res << '\n';


	return 0;
}