#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 1e18;


int weight[800800];
int tree[1 << 21];
int lazy[1 << 21];

void prop(int nidx, int st, int en) {
	if (lazy[nidx] == 0) {
		return;
	}
	//tree[nidx] 

	tree[nidx] += lazy[nidx] * (weight[en] - (st == 0 ? 0 : weight[st - 1]));
	lazy[nidx << 1] += lazy[nidx];
	lazy[nidx << 1 | 1] += lazy[nidx];
	lazy[nidx] = 0;
}

void update(int nidx, int st, int en, int le, int ri) {
	//cerr << st << ' ' << en << ' ' << le << ' ' << ri << endl;

	prop(nidx, st, en);


	if (st > ri || en < le || le > ri) {
		return;
	}

	if (le <= st && en <= ri) {
		tree[nidx] += weight[en] - (st == 0 ? 0 : weight[st - 1]);
		if (st != en) {
			lazy[nidx << 1] += 1;
			lazy[nidx << 1 | 1] += 1;
		}
		return;
	}

	int mid = (st + en) / 2;

	update(nidx << 1, st, mid, le, ri);
	update(nidx << 1 | 1, mid + 1, en, le, ri);

	tree[nidx] = tree[nidx << 1] + tree[nidx << 1 | 1];
}


int solve(int nidx, int st, int en, int le, int ri) {
	prop(nidx, st, en);
	if (st > ri || en < le || le > ri) {
		return 0;
	}

	if (le <= st && en <= ri) {
		return tree[nidx];
	}

	int mid = (st + en) / 2;

	return solve(nidx << 1, st, mid, le, ri) + solve(nidx << 1 | 1, mid + 1, en, le, ri);
}


struct Query {
	int le, ri, idx;
	Query(int le = 0, int ri = 0, int idx = 0) : le(le), ri(ri), idx(idx) {}
	operator tuple<int&, int&, int&>() {
		return tuple<int&, int&, int&>(le, ri, idx);
	}
	bool operator<(Query O) {
		return le + ri < O.le + O.ri;
	}
};


signed main() {
	ios::sync_with_stdio(0);
	cin.tie(0);

	int n, m, Q; cin >> n >> m >> Q;
	vector<int> zip(2*m + 2*Q);
	vector<tuple<int, int, int>> upd_query(m);

	vector<int> vzip(m);

	for (int i = 0; i < m; i++) {
		int a, b, v; cin >> a >> b >> v;
		vzip[i] = v;
		++b;
		upd_query[i] = { v,a,b };
		zip[2 * i] = a;
		zip[2 * i + 1] = b;
	}
	sort(all(upd_query));

	sort(all(vzip));
	vzip.erase(unique(all(vzip)), vzip.end());

	//f/*or (int i = 0; i < m; i++) {
	//	int v, a, b;
	//	tie(v, a, b) = upd_query[i];
	//	v = lower_bound(all(vzip), v) - vzip.begin();
	//	a = lower_bo
	//}*/

	vector<int> th(Q);
	vector<int> X(Q), Y(Q);

	for (int i = 0; i < Q; i++) {
		int x, y, j; cin >> x >> y >> j;
		++y;
		th[i] = j;
		X[i] = x;
		Y[i] = y;
		zip[2 * m + 2 * i] = x;
		zip[2 * m + 2 * i + 1] = y;
	}

	sort(all(zip));
	zip.erase(unique(all(zip)), zip.end());

	for (int i = 0; i < sz(zip) - 1; i++) {
		weight[i] = zip[i + 1] - zip[i];
		//cerr << weight[i] << ' ' << zip[i] << ' ' << zip[i + 1] << endl;
		if (i != 0) {
			weight[i] += weight[i - 1];
		}
	}


	//sum[0] = weight[0];
	

	for (int i = 0; i < m; i++) {
		int v, a, b;
		tie(v, a, b) = upd_query[i];
		v = lower_bound(all(vzip), v) - vzip.begin();
		a = lower_bound(all(zip), a) - zip.begin();
		b = lower_bound(all(zip), b) - zip.begin();
		upd_query[i] = { v,a,b };
		//cerr << v << endl;
	}

	for (int i = 0; i < Q; i++) {
		X[i] = lower_bound(all(zip), X[i]) - zip.begin();
		Y[i] = lower_bound(all(zip), Y[i]) - zip.begin();
	}


	vector<Query> pbs(Q);
	for (int i = 0; i < Q; i++) {
		pbs[i] = { 0, sz(vzip) - 1, i };
	} 
	

	vector<int> res(Q);

	bool first = true;

	vector<Query> nxt_pbs;

	while (sz(pbs)) {
		nxt_pbs.clear();

		memset(tree, 0, sizeof(tree));
		memset(lazy, 0, sizeof(lazy));

		if (first) {
			first = false;
		}
		else {
			sort(all(pbs));
		}

		for (int i = 0,j=-1; i < sz(pbs); i++) {
			//cerr << i << ' ' << j << endl;

			int le, ri, idx;
			tie(le, ri, idx) = pbs[i];

			int mid = (le + ri) / 2;

			//cerr << get<0>(upd_query[j + 1]) << ' ' << mid << endl;
			while (j + 1 < sz(upd_query) && get<0>(upd_query[j + 1]) <= mid) {
				//cerr << "HI" << endl;
				++j;
				int v, a, b; 
				tie(v, a, b) = upd_query[j];

				update(1, 0, sz(zip) - 2, a, b - 1);
				/*if (mid == 0) {
					cerr << a << ' ' << b - 1 << endl;
				}*/
			}

			int x = X[idx], y = Y[idx];

			int ret = solve(1, 0, sz(zip) - 2, x, y - 1);

			//cerr << x << ' ' << y - 1 << endl;

			/*if (mid == 0) {
				cerr << ret << endl;
			}*/

			/*if (mid == 0) {
				cerr << solve(1, 0, sz(zip) - 2, 0, 0) << endl;
				cerr<<solve(1, 0, sz(zip) - 2, 1, 1)<<endl;
				cerr<<solve(1, 0, sz(zip) - 2, 2, 2)<<endl;
			}*/

			//cerr << j << ' ' << ret << endl;

			if (ret >= th[idx]) {
				//cerr << mid << endl;
				res[idx] = vzip[mid];
				ri = mid - 1;
			}
			else {
				le = mid + 1;
			}

			if (le <= ri) {
				nxt_pbs.emplace_back(le, ri, idx);
			}
		}


		swap(pbs, nxt_pbs);
	}


	for (int i = 0; i < Q; i++) {
		cout << res[i] << '\n';
	}
	
	

	return 0;
}