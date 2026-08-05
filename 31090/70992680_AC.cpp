#include <bits/stdc++.h>
#define int ll
using namespace std;
using ll = long long;

signed main()
{
	ios::sync_with_stdio(0);
	cin.tie(0);

	int t;
	cin >> t;
	while (t--)
	{
		int n;
		cin >> n;
		int r = n % 100;
		if ((n + 1) % r == 0)
		{
			cout << "Good" << '\n';
		}
		else
		{
			cout << "Bye" << '\n';
		}
	}

	return 0;
}