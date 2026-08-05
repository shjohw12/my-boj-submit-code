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

	int n, Q; cin >> n >> Q;

	vector<tuple<int, int, int, int>> query(Q);
	vector<pi> edges;
	for (int i = 0; i < Q; i++) {
		int a, b, c, d; cin >> a >> b >> c;
		if (b > c) {
			swap(b, c);
		}
		if (a == 0) {
			cin >> d;
		}
		if (a != 2) {
			edges.emplace_back(b, c);
		}
		else {
			d = i;
		}
		query[i] = tuple<int, int, int, int>(a, b, c, d);
	}

	sort(all(edges));
	edges.erase(unique(all(edges)), edges.end());

	map<int, pi> mp;

	vector<tuple<int, int, int, int>> lives;

	for (int i = 0; i < Q; i++) {
		int a, b, c, d;
		tie(a, b, c, d) = query[i];

		if (a != 2) {
			int idx = lower_bound(all(edges), pi(b, c)) - edges.begin();
			if (a == 0) {
				mp[idx] = pi(i, d);
			}
			else {
				auto it = mp.find(idx);
				lives.emplace_back(idx, it->second.first, i, it->second.second);
				mp.erase(it);
			}
		}
	}

	{
		auto it = mp.begin();
		while (it != mp.end()) {
			lives.emplace_back(it->first, it->second.first, Q - 1, it->second.second);
			++it;
		}
	}


	int le, ri, cur_edge, cur_weight;

	vector<vector<pi>> live_edges(4 * Q);

	function<void(int, int, int)> add = [&](int nidx, int st, int en) {
		if (le <= st && en <= ri) {
			live_edges[nidx].emplace_back(cur_edge, cur_weight);
			return;
		}
		if (st > ri || en < le || le > ri) {
			return;
		}
		int mid = (st + en) / 2;
		add(nidx * 2, st, mid);
		add(nidx * 2 + 1, mid + 1, en);
	};

	vector<int> res(Q, -1);

	// dsu
	struct dsu {
		vector<int> par, rnk;
		vector<tuple<int, int, int>> stk;

		void init(int n) {
			par.resize(n, -1);
			rnk.resize(n);
		}

		int Find(int x) {
			if (par[x] == -1) {
				return x;
			}
			return Find(par[x]);
		}

		bool connected(int x, int y) {
			x = Find(x), y = Find(y);
			return x == y;
		}

		bool Union(int x, int y) {
			x = Find(x), y = Find(y);
			if (x != y) {
				if (rnk[x] > rnk[y]) {
					swap(x, y);
				}
				stk.push_back({ x, y, rnk[x] == rnk[y] });
				if (rnk[x] == rnk[y]) {
					rnk[y] += 1;
				}
				par[x] = y;
				return true;
			}
			return false;
		}

		void rollback() {
			assert(sz(stk) > 0);
			int a, b, c;
			tie(a, b, c) = stk.back();
			par[a] = -1;
			if (c == 1) {
				rnk[b] -= 1;
			}
			stk.pop_back();
		}
	} dsu[10];

	for (int i = 0; i < 10; i++) {
		dsu[i].init(n);
	}

	function<void(int, int, int)> solve = [&](int nidx, int st, int en) {
		vector<int> stk;

		for (int i = 0; i < sz(live_edges[nidx]); i++) {
			int edge_idx, weight;
			tie(edge_idx, weight) = live_edges[nidx][i];

			int x, y;
			tie(x, y) = edges[edge_idx];

			for (int j = weight; j < 10; j++) {
				bool r = dsu[j].Union(x, y);
				if (r) {
					stk.push_back(j);
				}
			}
		}

		if (st == en) {
			int a, b, c, d;
			tie(a, b, c, d) = query[st];

			if (a == 2) {
				for (int j = 0; j < 10; j++) {
					if (dsu[j].connected(b, c)) {
						res[st] = j;
						break;
					}
				}
			}

			for (auto x : stk) {
				dsu[x].rollback();
			}

			return;
		}

		int mid = (st + en) / 2;
		solve(nidx * 2, st, mid);
		solve(nidx * 2 + 1, mid + 1, en);

		for (auto x : stk) {
			dsu[x].rollback();
		}
	};

	for (int i = 0; i < sz(lives); i++) {
		int a, b, c, d;
		// a번 에지, b-c 구간, 가중치 d
		tie(a, b, c, d) = lives[i];
		cur_edge = a;
		le = b, ri = c;
		cur_weight = d;
		add(1, 0, Q - 1);
	}

	solve(1, 0, Q - 1);

	for (int i = 0; i < Q; i++) {
		if (get<0>(query[i]) == 2) {
			cout << res[i] << '\n';
		}
	}




	return 0;
}