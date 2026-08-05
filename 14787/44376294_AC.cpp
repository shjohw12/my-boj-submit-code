#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 1e18;


int V[100100];


struct kth_tree {
	int tree[100100];
	int tree_sz;

	void init(int sz) {
		tree_sz = sz;
		for (int i = 1; i <= sz; i++) {
			tree[i] = 0;
		}
	}

	void update(int idx) {
		while (idx <= tree_sz) {
			tree[idx] += 1;
			idx += idx & -idx;
		}
	}

	int find_kth(int k) {
		int ret = 0;
		for (int i = 19; i >= 0; i--) {
			if ((ret | 1 << i) > tree_sz) {
				continue;
			}
			if (tree[ret | 1 << i] < k) {
				k -= tree[ret |= 1 << i];
			}
		}
		return ret + 1;
	}
} kth_tree;

struct xor_tree {
	int tree[100100];
	int tree_sz;

	void init(int sz) {
		tree_sz = sz;
		for (int i = 1; i <= sz; i++) {
			tree[i] = 0;
		}
	}

	void update(int idx, int val) {
		while (idx <= tree_sz) {
			tree[idx] ^= val;
			idx += idx & -idx;
		}
	}

	int solve(int idx) {
		int ret = 0;
		while (idx) {
			ret ^= tree[idx];
			idx -= idx & -idx;
		}
		return ret;
	}
} xor_tree;



signed main() {
	ios::sync_with_stdio(0);
	cin.tie(0);

	int TC; cin >> TC;
	while (TC--) {
		int Q; cin >> Q;
		vector<pi> query(Q);
		vector<pi> zip;
		for (int i = 0; i < Q; i++) {
			string t; cin >> t;
			int x; cin >> x;
			query[i] = pi(t == "insert" ? 0 : 1, x);
			if (t == "insert") {
				zip.emplace_back(x, i);
			}
		}

		sort(all(zip), greater<pi>());

		kth_tree.init(sz(zip));
		xor_tree.init(sz(zip));

		for (int i = 0; i < sz(zip); i++) {
			V[i + 1] = zip[i].first;
		}

		int num = 0;

		for (int i = 0; i < Q; i++) {
			int x = query[i].second;
			// insert
			if (query[i].first == 0) {
				++num;
				int idx = lower_bound(all(zip), pi(x, i), greater<pi>()) - zip.begin() + 1;
				kth_tree.update(idx);
				xor_tree.update(idx, V[idx]);
			}
			else {
				x = min(x, num);
				int idx = kth_tree.find_kth(x);
				cout << xor_tree.solve(idx) << '\n';
			}
		}

	}


	return 0;
}