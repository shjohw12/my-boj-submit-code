#include <bits/stdc++.h>
using namespace std;

signed main()
{
	ios::sync_with_stdio(0);
	cin.tie(0);

	int n, m;
	cin >> n >> m;

	map<pair<int, int>, vector<int>> ma;

	for (int i = 0; i < n; i++)
	{
		int x, y;
		cin >> x >> y;

		int g = gcd(abs(x), abs(y));

		ma[pair(x / g, y / g)].push_back(max(abs(x), abs(y)));
	}

	int res = 0;

	for (auto &[k, v] : ma)
	{
		sort(v.begin(), v.end());
	}

	for (int i = 0; i < m; i++)
	{
		int x, y;
		cin >> x >> y;

		int g = gcd(abs(x), abs(y));

		auto it = ma.find(pair(x / g, y / g));

		if (it == ma.end())
		{
			continue;
		}

		auto &v = it->second;

		res = max(res, int(v.size()) - int(v.end() - upper_bound(v.begin(), v.end(), max(abs(x), abs(y)))));
	}

	cout << res << '\n';

	return 0;
}