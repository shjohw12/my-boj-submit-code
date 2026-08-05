#include <bits/stdc++.h>
using namespace std;

const string s = "WelcomeToSMUPC";

int main()
{
	ios::sync_with_stdio(0);
	cin.tie(0);

	int n;
	cin >> n;

	n = (n - 1) % 14;

	cout << s[n] << '\n';

	return 0;
}