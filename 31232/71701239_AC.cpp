#include <bits/stdc++.h>
#define int ll
using namespace std;
using ll = long long;

vector<vector<int>> adj;
vector<int> weights;
vector<int> sub;

void getsub(int cur, int p)
{
	sub[cur] = weights[cur];
	for (auto nxt : adj[cur])
	{
		if (nxt == p)
		{
			continue;
		}
		getsub(nxt, cur);
		sub[cur] += sub[nxt];
	}
}

multiset<int> se1;
multiset<int> se3;

int a;
int res = (int)2e9;

int getv(int a, int b, int c)
{
	return (abs(a - b) + abs(a - c) + abs(b - c)) / 2;
}

void solve(int cur, int p)
{
	int b = sub[cur];

	se3.erase(se3.find(b));

	if (cur != 0)
	{
		// (i) se1에 있는 x
		// a-x
		// x-b
		// b

		auto it = se1.lower_bound((a + b) / 2);

		if (it != se1.end())
		{
			int x = *it;
			res = min(res, getv(a - x, x - b, b));
		}
		if (it != se1.begin())
		{
			--it;
			int x = *it;
			res = min(res, getv(a - x, x - b, b));
		}

		se1.insert(b);
	}

	for (auto nxt : adj[cur])
	{
		if (nxt == p)
		{
			continue;
		}
		solve(nxt, cur);
	}

	if (cur != 0)
	{
		// (ii) se3에 있는 x
		// b
		// x
		// a-b-x

		auto it = se3.lower_bound((a - b) / 2);

		if (it != se3.end())
		{
			int x = *it;
			res = min(res, getv(b, x, a - b - x));
		}
		if (it != se3.begin())
		{
			--it;
			int x = *it;
			res = min(res, getv(b, x, a - b - x));
		}

		se1.erase(se1.find(b));
	}
}

signed main()
{
	ios::sync_with_stdio(0);
	cin.tie(0);

	int N;
	cin >> N;

	adj.resize(N);
	weights.resize(N);
	sub.resize(N);

	for (int i = 0; i < N; i++)
	{
		cin >> weights[i];
		weights[i] += weights[i];
	}

	for (int i = 0; i < N - 1; i++)
	{
		int a, b;
		cin >> a >> b;
		--a, --b;
		adj[a].push_back(b);
		adj[b].push_back(a);
	}

	getsub(0, -1);
	for (int i = N - 1; i >= 0; i--)
	{
		se3.insert(sub[i]);
	}

	a = sub[0];

	solve(0, -1);

	cout << res << '\n';

	return 0;
}