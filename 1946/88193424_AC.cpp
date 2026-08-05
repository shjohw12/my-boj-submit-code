#include <bits/stdc++.h>
using namespace std;

int main()
{
	ios::sync_with_stdio(0);
	cin.tie(0);

	int T;
	cin >> T;
	while (T--)
	{
		int n;
		cin >> n;
		vector<pair<int, int>> a(n);

		for (int i = 0; i < n; i++)
		{
			cin >> a[i].first >> a[i].second;
		}

		sort(a.begin(), a.end());

		int ans = 1;
		int prv = a[0].second;

		for (int i = 1; i < n; i++)
		{
			if (a[i].second < prv)
			{
				ans++;
				prv = a[i].second;
			}
		}

		cout << ans << '\n';
	}

	return 0;
}