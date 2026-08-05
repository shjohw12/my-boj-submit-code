#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 1e18;

struct Query {
	int l, r, idx;
	Query(int l = 0, int r = 0, int idx = 0) : l(l), r(r), idx(idx) {}
	operator tuple<int&, int&, int&>() {
		return tuple<int&, int&, int&>(l, r, idx);
	};
};

int n, m;

int A[200200];
int res[200200];

int dpL[200200][20];
int dpR[200200][20];

const int mod = int(1e9) + 7;

void solve(int le, int ri, vector<Query>& query) {
	if (le == ri) {
		for (int i = 0; i < sz(query); i++) {
			int l, r, idx;
			tie(l, r, idx) = query[i];
			res[idx] = (A[l] % m == 0) + 1;
		}
		return;
	}

	int mid = (le + ri) / 2;


	for (int i = le; i <= mid+1; i++) {
		for (int j = 0; j < m; j++) {
			dpL[i][j] = 0;
		}
	}

	for (int i = mid; i <= ri; i++) {
		for (int j = 0; j < m; j++) {
			dpR[i][j] = 0;
		}
	}

	dpL[mid + 1][0] = 1;
	dpR[mid][0] = 1;

	for (int i = mid + 1; i >= le + 1; i--) {
		for (int j = 0; j < m; j++) {
			dpL[i - 1][j] = dpL[i][j];
		}

		for (int j = 0; j < m; j++) {
			int jj = (j + A[i - 1]) % m;
			dpL[i - 1][jj] += dpL[i][j];
			dpL[i - 1][jj] % mod;
		}
	}

	for (int i = mid; i < ri; i++) {
		for (int j = 0; j < m; j++) {
			dpR[i + 1][j] = dpR[i][j];
		}
		for (int j = 0; j < m; j++) {
			int jj = (j + A[i + 1]) % m;
			dpR[i + 1][jj] += dpR[i][j];
			dpR[i + 1][jj] %= mod;
		}
	}


	vector<Query> L, R;

	for (int i = 0; i < sz(query); i++) {
		int l, r, idx;
		tie(l, r, idx) = query[i];

		if (r <= mid) {
			L.push_back(query[i]);
		}
		else if (l >= mid + 1) {
			R.push_back(query[i]);
		}
		else {
			for (int j = 0; j < m; j++) {
				res[idx] += dpL[l][j] * dpR[r][j == 0 ? 0 : m - j] % mod;
				res[idx] %= mod;
			}
		}
	}

	if (sz(L) > 0) {
		solve(le, mid, L);
	}
	if (sz(R) > 0) {
		solve(mid + 1, ri, R);
	}
}

signed main() {
	ios::sync_with_stdio(0);
	cin.tie(0);

	cin >> n >> m;

	for (int i = 0; i < n; i++) {
		cin >> A[i];
	}

	int Q; cin >> Q;

	vector<Query> query(Q);
	for (int i = 0; i < Q; i++) {
		int l, r; cin >> l >> r;
		--l, --r;
		query[i] = Query(l, r, i);
	}

	solve(0, n - 1, query);


	for (int i = 0; i < Q; i++) {
		cout << res[i] << '\n';
	}



	return 0;
}