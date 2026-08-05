#include <bits/stdc++.h>
using namespace std;
 
int main()
{
	ios::sync_with_stdio(0);
	cin.tie(0);
 
	int n;
	cin >> n;
 
	vector<int> a(n);
	for (auto &x : a)
	{
		cin >> x;
	}
 
	vector<int> d(1, 1);
 
	for (int i = 2; i * i <= n; i++)
	{
		if (n % i == 0)
		{
			d.push_back(i);
			if (i * i != n)
			{
				d.push_back(n / i);
			}
		}
	}
 
	for (auto dv : d)
	{
		int sum = -1;
		bool ok = true;
		for (int i = 0; i < n;)
		{
			int mx = 1, mn = n;
			int j = i;
			for (; j < i + dv; j++)
			{
				mn = min(mn, a[j]);
				mx = max(mx, a[j]);
			}
 
			if (sum == -1)
			{
				sum = mx + mn;
			}
			else if (sum != mx + mn)
			{
				ok = false;
				break;
			}
 
			i = j;
		}
 
		if (ok)
		{
			cout << 1 << '\n';
			return 0;
		}
	}
 
	cout << 0 << '\n';
 
	return 0;
}
