#include <bits/stdc++.h>
using namespace std;

const string a = "aieou";

int main()
{
	ios::sync_with_stdio(0);
	cin.tie(0);

	int n;
	cin >> n;

	int v = n / 5;
	int i = n % 5;

	while (v--)
	{
		cout << 'V';
	}

	while (i--)
	{
		cout << 'I';
	}

	return 0;
}