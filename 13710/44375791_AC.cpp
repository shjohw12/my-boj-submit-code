#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 1e18;

int A[100100];
int P[30];
int cnt[30];

signed main() {
	ios::sync_with_stdio(0);
	cin.tie(0);


	int n; cin >> n;
	for (int i = 1; i <= n; i++) {
		cin >> A[i];
		for (int j = 0; j < 30; j++) {
			P[j] ^= A[i] >> j & 1;
			if (P[j] == 1) {
				cnt[j] += 1;
			}
		}
	}

	int res = 0;

	for (int i = 1; i <= n; i++) {
		for (int j = 0; j < 30; j++) {
			res += cnt[j] * (1 << j);
			if (A[i] >> j & 1) {
				cnt[j] = n - i - (cnt[j] - 1);
			}
		}
	}


	cout << res << '\n';


	return 0;
}