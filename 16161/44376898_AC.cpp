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

	int n; cin >> n;
	vector<int> a(n);
	for (int i = 0; i < n; i++) {
		cin >> a[i];
	}

	int res = 1;

	for (int l = 0, r = -1; l < n;) {
		while (r < n - 1 && (r == l - 1 || a[r] < a[r + 1])) {
			++r;
		}

		for (int i = r, j = r + 1; i >= l && j < n; i--, j++) {
			if (a[i] != a[j]) {
				break;
			}
			res = max(res, j - i + 1);
		}

		for (int i = r - 1, j = r + 1; i >= l && j < n; i--, j++) {
			if (a[i] != a[j]) {
				break;
			}
			res = max(res, j - i + 1);
		}


		l = r + 1;
		r = l - 1;
	}



	cout << res << '\n';


	return 0;
}