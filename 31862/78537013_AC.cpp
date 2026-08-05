#include <bits/stdc++.h>
using namespace std;

signed main()
{
	ios::sync_with_stdio(0);
	cin.tie(0);

	int n, m, k;
	cin >> n >> m >> k;

	--k;

	vector<int> score(n);
	vector<pair<int, int>> notyet;

	while (m--)
	{
		int a, b, c;
		cin >> a >> b >> c;
		--a, --b;
		if (c == 1)
		{
			score[a]++;
		}
		else if (c == 2)
		{
			score[b]++;
		}
		else
		{
			notyet.emplace_back(a, b);
		}
	}

	int si = notyet.size();

	int ma = *max_element(score.begin(), score.end());

	int macnt = 0;

	for (auto x : score)
	{
		if (x == ma)
		{
			macnt++;
		}
	}

	int res = 0;

	for (int bit = 0; bit < 1 << si; bit++)
	{
		int herema = ma;
		int heremacnt = macnt;

		for (int i = 0; i < si; i++)
		{
			int win;

			if (bit >> i & 1)
			{
				win = notyet[i].first;
			}
			else
			{
				win = notyet[i].second;
			}

			score[win]++;
			if (score[win] > herema)
			{
				herema = score[win];
				heremacnt = 1;
			}
			else if (score[win] == herema)
			{
				heremacnt++;
			}
		}

		if (score[k] == herema && heremacnt == 1)
		{
			++res;
		}

		for (int i = 0; i < si; i++)
		{
			int win;

			if (bit >> i & 1)
			{
				win = notyet[i].first;
			}
			else
			{
				win = notyet[i].second;
			}

			score[win]--;
		}
	}

	cout << res << '\n';

	return 0;
}