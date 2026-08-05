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

		set<int> s1, s2;

		for (int j = i; !vis[j]; j = (j + k) % n)
		{
			vis[j] = 1;
			s1.insert(j);
			s2.insert(a[j]);
		}

		if (s1 != s2)
		{
			cout << "NO" << '\n';
			return 0;
		}
	}

	cout << "YES" << '\n';

	return 0;
}