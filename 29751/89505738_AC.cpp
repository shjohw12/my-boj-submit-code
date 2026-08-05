#include <bits/stdc++.h>
using namespace std;

int main()
{
	ios::sync_with_stdio(0);
	cin.tie(0);

	int w, h;
	cin >> w >> h;

	int s = w * h;

	cout << s / 2;
	if (s % 2 != 0)
	{
		cout << ".5";
	}
	else
	{
		cout << ".0";
	}
	cout << '\n';

	return 0;
}