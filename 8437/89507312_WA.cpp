#include <bits/stdc++.h>
using namespace std;

int main()
{
	ios::sync_with_stdio(0);
	cin.tie(0);

	// x + (x+a) = b
	// 2x=(b-a)

	int a, b;
	cin >> a >> b;
	cout << (a - b) / 2 + a << '\n'
		 << (a - b) / 2 << '\n';

	return 0;
}