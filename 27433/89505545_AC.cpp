#include <bits/stdc++.h>
using namespace std;

int main()
{
	ios::sync_with_stdio(0);
	cin.tie(0);

	int n;
	cin >> n;
	long long a = 1;
	for (int i = 2; i <= n; i++)
	{
		a *= i;
	}

	cout << a << '\n';

	return 0;
}