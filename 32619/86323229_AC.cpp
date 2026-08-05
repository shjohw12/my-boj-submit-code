#include <bits/stdc++.h>
using namespace std;

vector<set<int>> adj;
vector<int> deg;

int main()
{
	ios::sync_with_stdio(0);
	cin.tie(0);

	int n;
	cin >> n;

	adj.resize(n);
	deg.resize(n);

	for (int i = 0; i < n + 1; i++)
	{
		int a, b;
		cin >> a >> b;
		--a, --b;
		adj[a].insert(b);
		adj[b].insert(a);
		deg[a]++;
		deg[b]++;
	}

	queue<int> que;

	for (int i = 0; i < n; i++)
	{
		if (deg[i] == 1)
		{
			que.push(i);
		}
	}

	int treecut = 0;

	while (!que.empty())
	{
		++treecut;

		int a = que.front();
		que.pop();

		int b = *adj[a].begin();

		adj[a].erase(b);
		adj[b].erase(a);

		deg[a]--;
		deg[b]--;

		if (deg[b] == 1)
		{
			que.push(b);
		}
	}

	vector<int> d3;

	int d4 = -1;

	for (int i = 0; i < n; i++)
	{
		if (deg[i] == 4)
		{
			d4 = i;
			break;
		}

		if (deg[i] == 3)
		{
			d3.push_back(i);
		}
	}

	if (d4 != -1)
	{
		int res = 1e9;
		for (auto x : adj[d4])
		{
			int par = d4;

			int cur = 0;

			while (1)
			{
				cur += 1;
				if (x == d4)
				{
					break;
				}

				int nxt = *adj[x].begin();
				if (nxt == par)
				{
					nxt = *next(adj[x].begin());
				}

				tie(x, par) = pair(nxt, x);
			}

			res = min(res, cur);
		}

		cout << res + treecut << '\n';

		return 0;
	}

	int pp = d3[0];
	int qq = d3[1];

	bool two = false;

	for (auto x : adj[pp])
	{
		int par = pp;

		while (1)
		{
			if (deg[x] == 3)
			{
				if (x == pp)
				{
					two = true;
				}
				break;
			}

			int nxt = *adj[x].begin();
			if (nxt == par)
			{
				nxt = *next(adj[x].begin());
			}

			tie(x, par) = pair(nxt, x);
		}

		if (two)
		{
			break;
		}
	}

	if (two)
	{
		for (auto x : adj[pp])
		{
			int par = pp;

			int res = 0;

			while (1)
			{
				++res;
				if (x == pp || x == qq)
				{
					if (x == qq)
					{
						cout << res + treecut << '\n';
						return 0;
					}
					break;
				}

				int nxt = *adj[x].begin();
				if (nxt == par)
				{
					nxt = *next(adj[x].begin());
				}

				tie(x, par) = pair(nxt, x);
			}
		}

		return 0;
	}

	int res = 1e9;

	for (auto x : adj[pp])
	{
		int par = pp;

		int cur = 0;

		while (1)
		{
			++cur;
			if (x == pp || x == qq)
			{
				res = min(res, cur);
				break;
			}

			int nxt = *adj[x].begin();
			if (nxt == par)
			{
				nxt = *next(adj[x].begin());
			}

			tie(x, par) = pair(nxt, x);
		}
	}

	cout << res + treecut << '\n';

	return 0;
}