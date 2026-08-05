#include <bits/stdc++.h>
using namespace std;

int main()
{
	ios::sync_with_stdio(0);
	cin.tie(0);

	int a, b;
	cin >> a >> b;

	if (a < b)
	{
		cout << -1 << ' ' << -1 << '\n';
		return 0;
	}

	int n;
	cin >> n;

	vector<int> L(n);

	map<int, pair<int, int>> R;

	for (int i = 0; i < n; i++)
	{
		int l, r;
		cin >> l >> r;

		L[i] = l;

		if (R.count(r) == 0)
		{
			R[r] = pair(i, -1);
		}
		else
		{
			R[r].second = i;
		}
	}

	int dif = 1000000000;

	pair<int, int> res = {-1, -1};

	L.push_back(0);

	for (int i = 0; i < n + 1; i++)
	{
		int l = L[i];
		if (a < b + l)
		{
			if (b + l - a < dif)
			{
				dif = b + l - a;
				res = pair(i + 1, -1);
			}
		}
		else
		{
			auto it = R.lower_bound(a - b - l + 1);
			if (it == R.end())
			{
				continue;
			}

			auto v = it->second;
			int r = it->first;
			if (v.first == i)
			{
				if (v.second == -1)
				{
					it = next(it);
					if (it == R.end())
					{
						continue;
					}
					v = it->second;
					r = it->first;
					if (b + l + r - a < dif)
					{
						dif = b + l + r - a;
						res = pair(i + 1, v.first + 1);
					}
				}
				else
				{
					if (b + l + r - a < dif)
					{
						dif = b + l + r - a;
						res = pair(i + 1, v.second + 1);
					}
				}
			}
			else
			{
				if (b + l + r - a < dif)
				{
					dif = b + l + r - a;
					res = pair(i + 1, v.first + 1);
				}
			}
		}
	}

	if (res.first == -1)
	{
		cout << "No" << '\n';
	}
	else
	{
		if (res.first == n+1) {
			res.first = -1;
		}
		cout << res.first << ' ' << res.second << '\n';
	}

	return 0;
}