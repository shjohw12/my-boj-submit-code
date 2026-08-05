#include <bits/stdc++.h>
using namespace std;

const string a = "aieou";

int main()
{
	ios::sync_with_stdio(0);
	cin.tie(0);

	long long a, b, c;
	cin >> a >> b >> c;

	cout << (a + b == c ? "correct!" : "wrong!") << '\n';

	return 0;
}