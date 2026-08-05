#include <bits/stdc++.h>
using namespace std;

int main()
{
	ios::sync_with_stdio(0);
	cin.tie(0);

	string s;
	cin >> s;

	int n = stoi(s);

	bool con = count(s.begin(), s.end(), '7') > 0;
	bool div = n % 7 == 0;

	if (!con && !div)
	{
		cout << 0 << '\n';
	}
	else if (!con && div)
	{
		cout << 1 << '\n';
	}
	else if (con && !div)
	{
		cout << 2 << '\n';
	}
	else
	{
		cout << 3 << '\n';
	}

	return 0;
}