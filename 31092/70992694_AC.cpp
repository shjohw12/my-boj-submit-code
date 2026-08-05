#include <bits/stdc++.h>
#define int ll
using namespace std;
using ll = long long;

signed main()
{
	ios::sync_with_stdio(0);
	cin.tie(0);

	int n, m, k;
	cin >> n >> m >> k;

	vector<tuple<char, int, int>> sti(m);

	map<char, int> buy;

	for (int i = 0; i < m; i++)
	{
		char c;
		int d, a;
		cin >> c >> d >> a;
		sti[i] = tuple(c, d, a);
		if (buy.find(c) == buy.end())
		{
			buy[c] = a;
		}
		else
		{
			buy[c] = min(buy[c], a);
		}
	}

	vector<int> board(n);
	for (auto &x : board)
	{
		cin >> x;
	}

	string s;
	cin >> s;

	map<char, int> ma;
	map<char, multiset<int>> ma2;

	int res = 1e9;

	for (int i = 0; i + k - 1 < n; i++)
	{
		int cost = 0;

		for (int j = 0; j < k; j++)
		{
			int id = board[i + j];
			--id;
			auto [c, d, a] = sti[id];
			// cout << c << ' ' << s[j] << endl;
			if (c == s[j])
			{
				continue;
			}
			cost += d;
			ma[c]++;
		}

		// i ~ i+k-1
		for (int j = 0; j < n; j++)
		{
			if (i <= j && j <= i + k - 1)
			{
				continue;
			}
			int id = board[j];
			--id;
			auto [c, d, a] = sti[id];
			ma2[c].insert(d);
		}

		for (int j = 0; j < k; j++)
		{
			int id = board[i + j];
			--id;
			auto [c, d, a] = sti[id];
			if (c == s[j])
			{
				continue;
			}
			if (ma[s[j]])
			{
				--ma[s[j]];
			}
			else
			{
				if (buy[s[j]] == 0 && ma2[s[j]].empty())
				{
					cost = 1e9;
					break;
				}

				if (buy[s[j]] == 0)
				{
					cost += *ma2[s[j]].begin();
					ma2[s[j]].erase(ma2[s[j]].begin());
				}
				else if (ma2[s[j]].empty())
				{
					cost += buy[s[j]];
				}
				else
				{
					if (*ma2[s[j]].begin() < buy[s[j]])
					{
						cost += *ma2[s[j]].begin();
						ma2[s[j]].erase(ma2[s[j]].begin());
					}
					else
					{
						cost += buy[s[j]];
					}
				}
			}
		}

		ma.clear();
		ma2.clear();

		res = min(res, cost);
	}

	cout << (res == (int)1e9 ? -1 : res) << '\n';

	return 0;
}