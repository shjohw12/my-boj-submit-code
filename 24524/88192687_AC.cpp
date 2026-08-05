#include <bits/stdc++.h>
using namespace std;

int main()
{
	ios::sync_with_stdio(0);
	cin.tie(0);

	string s, t;
	cin >> s >> t;

	vector<int> tong(t.size());
	vector<int> idx(26, -1);

	for (int i = 0; i < t.size(); i++)
	{
		idx[t[i] - 'a'] = i;
	}

	for (int i = 0; i < s.size(); i++)
	{
		int th = idx[s[i] - 'a'];

		if (th == -1)
		{
			continue;
		}

		if (th == 0)
		{
			tong[th]++;
		}
		else
		{
			if (tong[th - 1] < tong[th] + 1)
			{
				continue;
			}
			tong[th]++;
		}
	}

	cout << tong.back() << '\n';

	return 0;
}