#include <bits/stdc++.h>
using namespace std;

const string a = "aieou";

int main()
{
	ios::sync_with_stdio(0);
	cin.tie(0);

	int n;
	cin >> n;

	cout << n / 4 << '.';

	int r = n % 4;

	if (r == 0)
	{
		cout << 0;
	}
	else if (r == 1)
	{
		cout << 25;
	}
	else if (r == 2)
	{
		cout << 5;
	}
	else
	{
		cout << 75;
	}

	return 0;
}