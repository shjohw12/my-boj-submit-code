#include <bits/stdc++.h>
using namespace std;

int main()
{
	ios::sync_with_stdio(0);
	cin.tie(0);

	int n, k;
	cin >> n >> k;

	k = gcd(n, k);

	vector<int> a(n);

	for (auto &x : a)
	{
		cin >> x;
	}

	vector<int> b(n);

	for (int i = 0; i < k; i++)
	{
		vector<int> c;
		for (int j = i; j < n; j += k)
		{
			c.push_back(a[j]);
		}

		sort(c.begin(), c.end());

		for (int j = i, l = 0; j < n; j += k, l++)
		{
			b[j] = c[l];
		}
	}

	cout << (is_sorted(b.begin(), b.end()) ? "YES" : "NO") << '\n';

	return 0;
}