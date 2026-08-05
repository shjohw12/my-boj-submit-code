#include <bits/stdc++.h>
using namespace std;

const string a = "aieou";

int main()
{
	ios::sync_with_stdio(0);
	cin.tie(0);

	int n;
	cin >> n;
	string s;
	cin >> s;

	int r = 0;

	for (auto x : s)
	{
		if (count(a.begin(), a.end(), x) == 1)
		{
			++r;
		}
	}

	cout << r << '\n';

	return 0;
}