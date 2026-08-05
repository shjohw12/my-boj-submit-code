#include <bits/stdc++.h>
using namespace std;

int main()
{
	ios::sync_with_stdio(0);
	cin.tie(0);

	int a, w, v;
	cin >> a >> w >> v;

	cout << (a * v <= w ? 1 : 0) << '\n';

	return 0;
}