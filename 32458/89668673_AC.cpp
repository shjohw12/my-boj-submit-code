#include <bits/stdc++.h>
using namespace std;

const string a = "aieou";

int main()
{
	ios::sync_with_stdio(0);
	cin.tie(0);

	string s;
	cin >> s;

	for (auto x : s)
	{
		if (x == '.')
		{
			break;
		}

		cout << x;
	}

	return 0;
}