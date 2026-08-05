#include<bits/stdc++.h>
using namespace std;

int main() {
	ios::sync_with_stdio(0);
	cin.tie(0);

	int x;
	cin >> x;

	for (int i = x + 1; i <= 9999; i++) {
		string s = to_string(i);

		int f = (s[0] - '0') * 10 + (s[1] - '0');
		int b = (s[2] - '0') * 10 + (s[3] - '0');

		int su = f + b;
		su = su * su;

		if (su == i) {
			cout << i << '\n';
			return 0;
		}
	}
	cout << -1 << '\n';

	return 0;
}