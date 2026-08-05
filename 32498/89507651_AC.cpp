#include <bits/stdc++.h>
using namespace std;

int main()
{
	ios::sync_with_stdio(0);
	cin.tie(0);

	int n;
	cin >> n;
	int c = 0;
	while (n--)
	{
		int a;
		cin >> a;
		if (a % 2 != 0)
		{
			++c;
		}
	}

	cout << c << '\n';

	return 0;
}