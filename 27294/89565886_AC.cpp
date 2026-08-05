#include <bits/stdc++.h>
using namespace std;

int main()
{
	ios::sync_with_stdio(0);
	cin.tie(0);

	int t, s;
	cin >> t >> s;

	bool jum = 12 <= t && t <= 16;
	bool sool = s == 1;

	if (sool || !jum)
	{
		cout << 280 << '\n';
	}
	else
	{
		cout << 320 << '\n';
	}

	return 0;
}