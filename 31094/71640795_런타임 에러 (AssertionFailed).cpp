#include <bits/stdc++.h>
#define int ll
using namespace std;
using ll = long long;

vector<int> R;
vector<int> Z;
vector<vector<pair<int, int>>> adj;
vector<int> lv;

int pare[100100];
int par[17][100100];
int rs[17][100100];	 // r 합
int zc[17][100100];	 // z != 1 개수
int zo[17][100100];	 // 내 위에서 처음 z != 1인 간선이 생기는 정점
int zoo[17][100100]; // 내 위에서 마지막으로 z != 1인 간선이 생기는 정점

void dfs(int cur, int p = -1)
{
	// cout << cur << ' ' << par[0][cur] << endl;
	for (auto [nxt, id] : adj[cur])
	{
		if (nxt == p)
		{
			continue;
		}
		// if (cur == 2 && nxt == 4)
		// {
		// cout << id << ' ' << R[id] << endl;
		// }
		pare[nxt] = id;
		lv[nxt] = lv[cur] + 1;
		par[0][nxt] = cur;
		rs[0][nxt] = R[id];
		zc[0][nxt] = Z[id] == 1 ? 0 : 1;
		zo[0][nxt] = Z[id] == 1 ? -1 : cur;
		zoo[0][nxt] = Z[id] == 1 ? -1 : cur;
		dfs(nxt, cur);
	}
}

int getlca(int a, int b)
{
	if (lv[a] < lv[b])
	{
		swap(a, b);
	}
	for (int i = 16; i >= 0; i--)
	{
		int p = par[i][a];
		if (lv[b] <= lv[p])
		{
			a = p;
		}
	}

	if (a == b)
	{
		return a;
	}

	for (int i = 16; i >= 0; i--)
	{
		if (par[i][a] != par[i][b])
		{
			a = par[i][a];
			b = par[i][b];
		}
	}

	return par[0][a];
}

// a로부터 l레벨 위에 있는 노드까지에 대해서 rs,zc
pair<int, int> getv(int a, int l)
{
	assert(l >= 0);
	int r = 0;
	int z = 0;

	for (int i = 16; i >= 0; i--)
	{
		if ((1LL << i) <= l)
		{

			l -= (1LL << i);
			r += rs[i][a];
			z += zc[i][a];
		}
	}

	return pair(r, z);
}

// a로부터 l레벨 위에 있는 노드
int getp(int a, int l)
{
	assert(l >= 0);
	for (int i = 16; i >= 0; i--)
	{
		if ((1LL << i) <= l)
		{

			l -= (1LL << i);
			a = par[i][a];
		}
	}

	return a;
}

pair<int, int> find(int a, int b)
{
	int o = -1;	 // 밑에
	int oo = -1; // 위에
	if (lv[a] > lv[b])
	{
		swap(a, b);
	}
	for (int i = 16; i >= 0; i--)
	{
		if (lv[b] - lv[a] < (1LL << i))
		{
			continue;
		}
		// cout << i << endl;
		// cout << zo[i][b] << ' ' << zoo[i][b] << endl;
		o = o == -1 ? zo[i][b] : o;
		oo = zoo[i][b] == -1 ? oo : zoo[i][b];
		b = par[i][b];
	}

	// assert(a == b);

	if (o == -1 || oo == -1)
	{
		assert(o == oo);
	}

	assert(oo != a);

	return pair(o, oo);
}
// 밑으로 a to b
int t2b(int a, int b, int e)
{
	if (e == 0)
	{
		return 0;
	}
	if (a == b)
	{
		return e;
	}
	assert(lv[a] < lv[b]);
	auto [_, oo] = find(a, b);
	// cout << oo << endl;
	if (oo == -1)
	{
		auto [r, _] = getv(b, lv[b] - lv[a]);
		e = max(e - r, 0LL);
		return e;
	}
	// int p = getp(oo, 1);
	int p = getp(b, lv[b] - lv[oo] - 1);
	// cout << p << endl;
	auto [r, __] = getv(oo, lv[oo] - lv[a]);
	// cout << r << endl;
	// int p = getp(a, lv[a] - lv[o] - 1);
	e = max(e - r, 0LL);
	int rr = rs[0][p];
	int z = Z[pare[p]];
	// cout << R << ' ' << z << endl;
	e = max(e - rr, 0LL) / z;
	if (e == 0)
	{
		return 0;
	}
	return t2b(p, b, e);
}

// 위로 a to b
int b2t(int a, int b, int e)
{
	if (e == 0)
	{
		return 0;
	}
	if (a == b)
	{
		return e;
	}
	assert(lv[a] > lv[b]);
	auto [o, _] = find(a, b);
	// cout << o << ' ' << _ << endl;
	if (o == -1)
	{
		auto [r, _] = getv(a, lv[a] - lv[b]);
		// cout << e << ' ' << r << endl;
		e = max(e - r, 0LL);
		return e;
	}
	auto [r, __] = getv(a, lv[a] - lv[o] - 1);
	int p = getp(a, lv[a] - lv[o] - 1);
	e = max(e - r, 0LL);
	int rr = rs[0][p];
	int z = Z[pare[p]];
	e = max(e - rr, 0LL) / z;
	if (e == 0)
	{
		return 0;
	}
	return b2t(o, b, e);
}

signed main()
{
	ios::sync_with_stdio(0);
	cin.tie(0);

	int N;
	cin >> N;

	R.resize(N - 1);
	Z.resize(N - 1);
	adj.resize(N);
	lv.resize(N);
	memset(zo, -1, sizeof(zo));
	memset(zoo, -1, sizeof(zoo));

	for (int i = 0; i < N - 1; i++)
	{
		int x, y, r, z;
		cin >> x >> y >> r >> z;
		--x, --y;
		R[i] = r;
		Z[i] = z;
		adj[x].emplace_back(y, i);
		adj[y].emplace_back(x, i);
	}

	dfs(0);

	for (int i = 1; i < 17; i++)
	{
		for (int j = 0; j < N; j++)
		{
			par[i][j] = par[i - 1][par[i - 1][j]];
			rs[i][j] = rs[i - 1][j] + rs[i - 1][par[i - 1][j]];
			zc[i][j] = zc[i - 1][j] + zc[i - 1][par[i - 1][j]];
			zo[i][j] = zo[i - 1][j] != -1 ? zo[i - 1][j] : zo[i - 1][par[i - 1][j]];
			zoo[i][j] = zoo[i - 1][par[i - 1][j]] != -1 ? zoo[i - 1][par[i - 1][j]] : zoo[i - 1][j];
		}
	}

	// cout << zo[0][8] << ' ' << zoo[0][8] << endl;
	// cout << zo[1][8] << ' ' << zoo[1][8] << endl;
	// cout << zo[2][8] << ' ' << zoo[2][8] << endl;
	// cout << zo[3][8] << ' ' << zoo[3][8] << endl;

	// cout << getlca(2, 3) << endl;

	int Q;
	cin >> Q;
	while (Q--)
	{
		int a, b, e;
		cin >> a >> b >> e;
		--a, --b;

		int lca = getlca(a, b);

		int u = a;
		int v = b;
		if (lv[u] > lv[v])
		{
			swap(u, v);
		}

		if (lca == u)
		{
			auto [_, z] = getv(v, lv[v] - lv[u]);
			// if (z > 60)
			// {
			// 	cout << 0 << '\n';
			// 	continue;
			// }
			if (lv[a] > lv[b])
			{
				cout << b2t(a, b, e) << '\n';
			}
			else
			{
				cout << t2b(a, b, e) << '\n';
			}
		}
		else
		{
			auto [_, z1] = getv(a, lv[a] - lv[lca]);
			auto [__, z2] = getv(b, lv[b] - lv[lca]);
			// if (z1 + z2 > 60)
			// {
			// 	cout << 0 << '\n';
			// 	continue;
			// }
			e = b2t(a, lca, e);
			// cout << e << endl;
			cout << t2b(lca, b, e) << '\n';
		}
	}

	return 0;
}