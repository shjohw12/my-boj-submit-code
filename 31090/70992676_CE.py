#include <bits/stdc++.h>
#define int ll
using namespace std;
using ll = long long;

signed main()
{
	ios::sync_with_stdio(0);
	cin.tie(0);

	int n;
	cin >> n;
	vector<int> po, ne;
	for (int i = 0; i < n; i++)
	{
		int a;
		cin >> a;
		if (a > 0)
		{
			po.push_back(a);
		}
		else
		{
			ne.push_back(-a);
		}
	}

	sort((po).begin(), (po).end());
	sort((ne).begin(), (ne).end());

	int pi = -1;
	int ni = -1;

	vector<int> res;

	for (int i = 0; i <= n; i++)
	{
		while (pi < int((po).size()) - 1 && po[pi + 1] <= i)
		{
			pi++;
		}

		while (ni < int((ne).size()) - 1 && ne[ni + 1] < i)
		{
			++ni;
		}

		if (ni + 1 + int((po).size()) - pi - 1 == i)
		{
			res.push_back(i);
		}
	}

	cout << int((res).size()) << '\n';
	for (auto x : res)
	{
		cout << x << ' ';
	}

	cout << '\n';
	return 0;
}