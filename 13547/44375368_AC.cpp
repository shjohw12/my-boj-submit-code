#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 1e18;

struct seg {
	int node[2 * 100100];

	int sz;

	int solve(int le, int ri) {
		int ret = 0;
		for (le += sz, ri += sz; le <= ri; le >>= 1, ri >>= 1) {
			if (le & 1) {
				ret += node[le];
				++le;
			}
			if (~ri & 1) {
				ret += node[ri];
				--ri;
			}
		}
		return ret;
	}

	void update(int idx, int val) {
		idx += sz;
		node[idx] += val;
		for (idx >>= 1; idx; idx >>= 1) {
			node[idx] += val;
		}
	}
} seg;


signed main() {
	ios::sync_with_stdio(0);
	cin.tie(0);

	int n; cin >> n;
	vector<int> a(n);
	vector<int> prv(n);
	vector<int> lst(1001001, -1);

	vector<tuple<int, int, int, int>> query;

	query.reserve(300300);
	for (int i = 0; i < n; i++) {
		cin >> a[i];

		prv[i] = lst[a[i]];
		lst[a[i]] = i;
		if (prv[i] != -1) {
			query.emplace_back(i, prv[i], 0, 0);
		}
	}
	int Q; cin >> Q;

	vector<int> res(Q);
	for (int i = 1; i <= Q; i++) {
		int l, r; cin >> l >> r;
		--l, --r;
		query.emplace_back(l - 1, l, r, -i);
		query.emplace_back(r, l, r, i);
		res[i - 1] = r - l + 1;
	}

	sort(all(query), [](auto a, auto b) {
		if (get<0>(a) != get<0>(b)) {
			return get<0>(a) < get<0>(b);
		}
		return abs(get<3>(a)) < abs(get<3>(b));
		});


	seg.sz = n;

	for (int q = 0; q < sz(query); q++) {
		int a, b, c, d;
		tie(a, b, c, d) = query[q];

		if (d == 0) {
			if (b != -1) {
				seg.update(b, 1);
			}
		}
		else if (d > 0) {
			res[d - 1] -= seg.solve(b, c);
		}
		else {
			d = -d;
			res[d - 1] += seg.solve(b, c);
		}
	}


	for (int i = 0; i < Q; i++) {
		cout << res[i] << '\n';
	}


	return 0;
}