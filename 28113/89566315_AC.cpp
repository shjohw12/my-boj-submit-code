#include <bits/stdc++.h>
using namespace std;

int main()
{
	ios::sync_with_stdio(0);
	cin.tie(0);

	int n, a, b;
	cin >> n >> a >> b;

	if (a == b)
	{
		cout << "Anything" << '\n';
	}
	else
	{
		cout << (a < b ? "Bus" : "Subway") << '\n';
	}

	return 0;
}