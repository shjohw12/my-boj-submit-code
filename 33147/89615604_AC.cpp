#include <bits/stdc++.h>
using namespace std;

int main()
{
	ios::sync_with_stdio(0);
	cin.tie(0);

	int n, k;
	cin >> n >> k;

	vector<int> a(n);

	for (auto &x : a)
	{
		cin >> x;
	}

	vector<int> vis(n);

	for (int i = 0; i < n; i++)
	{
		if (vis[i])
		{
			continue;
		}

		vector<int> v1, v2;

		for (int j = i; !vis[j]; j = (j + k) % n)
		{
			vis[j] = 1;
			v1.push_back(j);
			v2.push_back(a[j]);
		}

		sort(v1.begin(), v1.end());
		sort(v2.begin(), v2.end());

		if (v1 != v2)
		{
			cout << "NO" << '\n';
			return 0;
		}
	}

	cout << "YES" << '\n';

	return 0;
}