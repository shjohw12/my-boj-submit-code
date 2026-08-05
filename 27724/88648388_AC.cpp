#include <bits/stdc++.h>

using namespace std;

int main() {
	cin.tie(0);
	ios::sync_with_stdio(0);

	int n, m, k;
	cin >> n >> m >> k;

	if (__lg(k) + m <= __lg(n)) cout << __lg(k) + m;
	else cout << __lg(n);

	return 0;
}