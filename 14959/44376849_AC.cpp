#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 1e18;

signed main() {
	ios::sync_with_stdio(0);
	cin.tie(0);

	int n; cin >> n;
	vector<int> a(n);
	for (int i = 0; i < n; i++) {
		cin >> a[i];
	}

	reverse(all(a));

	vector<int> fail(n);

	for (int i = 1, j = 0; i < n; i++) {
		while (j && a[i] != a[j]) {
			j = fail[j-1];
		}
		if (a[i] == a[j]) {
			fail[i] = ++j;
		}
	}

	int k = n - 1, p = 1;

	for (int i = 1; i < n; i++) {
		int curp = i + 1 - fail[i];
		int curk = n - (i + 1);
		if (curp + curk < k + p) {
			p = curp;
			k = curk;
		}
		else if (curp + curk == k + p && curp < p) {
			p = curp;
			k = curk;
		}
	}

	cout << k << ' ' << p << '\n';



	return 0;
}