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


	int n, m; cin >> n >> m;
	vector<vector<array<int, 2>>> adj(n);

	vector<int> weight(m);
	vector<int> src(m);

	for (int i = 0; i < m; i++) {
		int a, b, w; cin >> a >> b >> w;
		--a, --b;
		weight[i] = w;
		src[i] = a;
		adj[a].push_back({ b, i });
	}

	int root;

	vector<int> sub(n);
	vector<int> parw(n);

	vector<vector<int>> tree_adj(n);


	vector<int> dist(n);

	priority_queue<pi, vector<pi>, greater<pi>> pq;

	auto dijk = [&](int root) {
		fill(all(dist), inf);
		fill(all(parw), -1);
		dist[root] = 0;

		pq.emplace(0, root);

		while (sz(pq)) {
			auto [d, cur] = pq.top(); pq.pop();

			if (dist[cur] != d) {
				continue;
			}


			for (auto [nxt, edgeidx] : adj[cur]) {
				int w = weight[edgeidx];

				if (dist[nxt] > d + w) {
					dist[nxt] = d + w;
					parw[nxt] = edgeidx;
					pq.emplace(d + w, nxt);
				}
			}


		}
	};



	function<void(int)> dfs = [&](int cur) {
		sub[cur] = 1;
		for (auto nxt : tree_adj[cur]) {
			dfs(nxt);
			sub[cur] += sub[nxt];
		}
	};


	vector<int> cnt(m);

	for (root = 0; root < n; root++) {

		for (int i = 0; i < n; i++) {
			tree_adj[i].clear();
		}

		dijk(root);

		for (int i = 0; i < n; i++) {
			if (parw[i] != -1) {
				int edgeidx = parw[i];
				int p = src[edgeidx];
				tree_adj[p].push_back(i);
			}
		}

		dfs(root);

		for (int i = 0; i < n; i++) {
			if (parw[i] != -1) {
				// 부모 간선 서브트리 크기 만큼 더해짐
				int edgeidx = parw[i];
				cnt[edgeidx] += sub[i];
			}
		}
	}

	vector<pi> ord;

	for (int i = 0; i < m; i++) {
		ord.emplace_back(cnt[i], -i);
	}

	sort(all(ord), greater<pi>());

	vector<int> res;

	for (int i = 0; i < m; i++) {
		if (ord[i].first == ord[0].first) {
			res.push_back(-ord[i].second);
		}
	}

	cout << sz(res) << '\n';

	for (auto x : res) {
		cout << x + 1 << ' ';
	}

	cout << '\n';



	return 0;
}