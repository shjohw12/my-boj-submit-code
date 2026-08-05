#include <bits/stdc++.h>
using namespace std;

int main()
{
	ios::sync_with_stdio(0);
	cin.tie(0);

	string s;
	cin >> s;

	for (auto x : s)
	{
		if ('a' <= x && x <= 'z')
		{
			cout << (x + 'A' - 'a');
		}
		else
		{
			cout << (x + 'a' - 'A');
		}
	}

	return 0;
}