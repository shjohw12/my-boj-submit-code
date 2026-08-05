#include <bits/stdc++.h>
using namespace std;

int main()
{
	ios::sync_with_stdio(0);
	cin.tie(0);

	int n;
	cin >> n;
	long long s = 0;
	while (n--)
	{
		long long a;
		cin >> a;
		s += a;
	}

	cout << s << '\n';

	return 0;
}