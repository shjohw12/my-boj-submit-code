#include <bits/stdc++.h>
using namespace std;

int main()
{
	ios::sync_with_stdio(0);
	cin.tie(0);

	int x;
	cin >> x;
	x = (x - 1) % 3;
	cout << ("UOS")[x] << '\n';

	return 0;
}