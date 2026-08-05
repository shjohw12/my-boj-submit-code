#include <bits/stdc++.h>
using namespace std;

int main()
{
	ios::sync_with_stdio(0);
	cin.tie(0);

	int n;
	cin >> n;

	cout << n * 78 / 100 << ' ' << n * 80 / 100 + n * 20 / 100 * 78 / 100 << '\n';

	return 0;
}