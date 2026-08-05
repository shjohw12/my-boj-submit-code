#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
const int inf = 1e18;

signed main() {
	ios::sync_with_stdio(0);
	cin.tie(0);

	string s; cin >> s;
	int n = sz(s);
	vector<int> fail(n);

	for (int i = 1, j = 0; i < sz(s); i++) {
		while (j && s[i] != s[j]) {
			j = fail[j - 1];
		}
		if (s[i] == s[j]) {
			fail[i] = ++j;
		}
	}

	vector<int> cnt(n);

	for (int i = 1; i < n - 1; i++) {
		++cnt[fail[i]];
	}

	int t = fail[n - 1];

	int res = -1;

	while (t) {
		if (cnt[t]) {
			res = t;
			break;
		}
		t = fail[t - 1];
	}


	if (res == -1) {
		cout << res << '\n';
	}
	else {
		cout << s.substr(0, res) << '\n';
	}




	return 0;
}