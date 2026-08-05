#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 1e18;


vector<pi> adj[500500];
int par[500500];
int in[500500];
int out[500500];
int D[500500];
int lv[500500];
pi euler[1001001];
pi table[20][1001001];

int type[500500];


void tour(int cur) {
	static int num = 0;
	in[cur] = ++num;

	euler[num] = pi(lv[cur], cur);

	for (int i = 0; i < sz(adj[cur]); i++) {
		int nxt, d;
		tie(nxt, d) = adj[cur][i];

		if (nxt != par[cur]) {
			par[nxt] = cur;
			lv[nxt] = lv[cur] + 1;
			D[nxt] = D[cur] + d;
			tour(nxt);
		}
	}

	out[cur] = ++num;

	euler[num] = pi(lv[cur], cur);
}

int getlca(int x, int y) {
	if (in[x] > in[y]) {
		swap(x, y);
	}

	if (out[y] <= out[x]) {
		return x;
	}

	int le = in[x];
	int ri = in[y];

	int lg = __lg(ri - le + 1);

	return par[min(table[lg][le], table[lg][ri - (1 << lg) + 1]).second];
}



vector<pi> cp_adj[500500];

int res;


int S[500500];
int T[500500];

void solve(int cur) {
	S[cur] = inf;
	T[cur] = inf;

	if (type[cur] == 1) {
		S[cur] = 0;
	}
	else if (type[cur] == 2) {
		T[cur] = 0;
	}

	for (int i = 0; i < sz(cp_adj[cur]); i++) {
		int nxt, w;
		tie(nxt, w) = cp_adj[cur][i];
		solve(nxt);
		S[cur] = min(S[cur], S[nxt] + w);
		T[cur] = min(T[cur], T[nxt] + w);
	}

	if (type[cur] == 1) {
		res = min(res, T[cur]);
	}
	else if (type[cur] == 2) {
		res = min(res, S[cur]);
	}
	else {
		res = min(res, S[cur] + T[cur]);
	}
}


signed main() {
	ios::sync_with_stdio(0);
	cin.tie(0);


	int n, Q; cin >> n >> Q;
	for (int i = 1; i < n; i++) {
		int a, b, c; cin >> a >> b >> c;
		adj[a].emplace_back(b, c);
		adj[b].emplace_back(a, c);
	}

	par[0] = -1;
	tour(0);


	for (int i = 1; i <= 2 * n; i++) {
		table[0][i] = euler[i];
	}

	for (int i = 1; i < 20; i++) {
		for (int j = 1; j <= 2 * n; j++) {
			table[i][j] = table[i - 1][j];
			if (j + (1 << (i - 1)) <= 2 * n) {
				table[i][j] = min(table[i][j], table[i - 1][j + (1 << (i - 1))]);
			}
		}
	}

	while (Q--) {
		int s, t; cin >> s >> t;

		vector<int> zip;

		zip.reserve(s + t);

		while (s--) {
			int a; cin >> a;
			zip.push_back(a);
			type[a] = 1;
		}
		while (t--) {
			int a; cin >> a;
			zip.push_back(a);
			type[a] = 2;
		}

		sort(all(zip), [](int a, int b) {
			return in[a] < in[b];
			});

		int sz = sz(zip);

		for (int i = 1; i < sz; i++) {
			int lca = getlca(zip[i - 1], zip[i]);

			zip.push_back(lca);
		}

		sort(all(zip), [](int a, int b) {
			return in[a] < in[b];
			});

		zip.erase(unique(all(zip)), zip.end());


		for (int i = 1; i < sz(zip); i++) {
			int lca = getlca(zip[i - 1], zip[i]);

			cp_adj[lca].emplace_back(zip[i], D[zip[i]] - D[lca]);
		}

		res = inf;

		solve(zip[0]);



		cout << res << '\n';


		for (auto x : zip) {
			type[x] = 0;
			cp_adj[x].clear();
		}
	}






	return 0;
}