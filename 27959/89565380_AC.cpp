#include <bits/stdc++.h>
using namespace std;

int main()
{
	ios::sync_with_stdio(0);
	cin.tie(0);

	int n, m;
	cin >> n >> m;

	cout << (100 * n >= m ? "Yes" : "No") << '\n';

	return 0;
}