#include <bits/stdc++.h>
using namespace std;

const string a = "aieou";

int main()
{
	ios::sync_with_stdio(0);
	cin.tie(0);

	int s, f;
	cin >> s >> f;

	cout << (f < s ? "flight" : "high speed rail") << '\n';

	return 0;
}