#include <bits/stdc++.h>
using namespace std;

vector<int> C;
vector<vector<int>> adj;

int U;

long long dp[10000][101];
long long tmp[101];

long long sq(int x)
{
	return x * x;
}

long long dfs(int x, int p)
{
	dp[x][C[x]] = sq(U - C[x]);

	for (auto nxt : adj[x])
	{
		if (nxt == p)
		{
			continue;
		}

		long long mn = dfs(nxt, x);

		memcpy(tmp, dp[x], sizeof(tmp));

		for (int i = 1; i <= U; i++)
		{
			if (dp[x][i] == -1)
			{
				continue;
			}

			dp[x][i] = dp[x][i] + mn;
		}

		for (int i = U; i >= 1; i--)
		{
			if (dp[x][i] == -1)
			{
				continue;
			}

			for (int j = 1; i + j <= U; j++)
			{
				if (dp[nxt][j] == -1)
				{
					continue;
				}
				if (dp[x][i + j] == -1)
				{
					dp[x][i + j] = tmp[i] + dp[nxt][j] - sq(U - i) - sq(U - j) + sq(U - (i + j));
				}
				else
				{
					dp[x][i + j] = min(dp[x][i + j], tmp[i] + dp[nxt][j] - sq(U - i) - sq(U - j) + sq(U - (i + j)));
				}
			}
		}
	}

	long long res = 1e18;

	for (int i = 1; i <= U; i++)
	{
		if (dp[x][i] == -1)
		{
			continue;
		}

		res = min(res, dp[x][i]);
	}

	return res;
}

int main()
{
	ios::sync_with_stdio(0);
	cin.tie(0);

	memset(dp, -1, sizeof(dp));

	int n;
	cin >> n;

	C.resize(n);
	adj.resize(n);

	for (auto &c : C)
	{
		cin >> c;
	}

	for (int i = 0; i < n - 1; i++)
	{
		int a, b;
		cin >> a >> b;

		--a, --b;

		adj[a].push_back(b);
		adj[b].push_back(a);
	}

	cin >> U;

	cout << dfs(0, -1) << '\n';

	return 0;
}