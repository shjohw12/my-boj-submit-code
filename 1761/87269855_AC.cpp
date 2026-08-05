#include <bits/stdc++.h>
using namespace std;

vector<vector<pair<int, int>>> adj;

int par[17][40040];
int dist[17][40040];
int lv[40040];

void dfs(int x, int p)
{

	for (auto [nxt, d] : adj[x])
	{
		if (nxt == p)
		{
			continue;
		}

		par[0][nxt] = x;
		dist[0][nxt] = d;

		lv[nxt] = lv[x] + 1;

		dfs(nxt, x);
	}
}

int getlca(int x, int y)
{
	if (lv[y] > lv[x])
	{
		swap(x, y);
	}

	for (int i = 16; i >= 0; i--)
	{
		int p = par[i][x];

		if (lv[p] < lv[y])
		{
			continue;
		}

		x = p;
	}

	if (x == y)
	{
		return x;
	}

	for (int i = 16; i >= 0; i--)
	{
		int p = par[i][x];
		int q = par[i][y];

		if (p == q)
		{
			continue;
		}

		x = p;
		y = q;
	}

	return par[0][x];
}

int main()
{
	int n;
	cin >> n;

	adj.resize(n);

	for (int i = 0; i < n - 1; i++)
	{
		int a, b, c;
		cin >> a >> b >> c;

		--a, --b;

		adj[a].emplace_back(b, c);
		adj[b].emplace_back(a, c);
	}

	dfs(0, -1);

	for (int i = 1; i < 17; i++)
	{
		for (int j = 0; j < n; j++)
		{

			par[i][j] = par[i - 1][par[i - 1][j]];
			dist[i][j] = dist[i - 1][j] + dist[i - 1][par[i - 1][j]];
		}
	}

	int m;
	cin >> m;

	while (m--)
	{
		int a, b;
		cin >> a >> b;

		--a, --b;

		int lca = getlca(a, b);

		cout << (long long)dist[16][a] + (long long)dist[16][b] - 2 * (long long)dist[16][lca] << '\n';
	}

	return 0;
}