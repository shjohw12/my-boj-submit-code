#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 1e18;


int n;
int A[300300];
int pf[300300];

struct Line {
	int a, b;
	Line(int a, int b) : a(a), b(b) {}
	int get(int x) {
		return a * x + b;
	}
	long double cross(Line O) {
		return (b - O.b) / (long double)(O.a - a);
	}
};

int solve() {
	for (int i = 1; i <= n; i++) {
		pf[i] = pf[i - 1] + A[i];
	}

	int ret = -inf;

	// 기울기 j, y절편 pf[j-1]


	vector<Line> stk(1, Line(0, 0));

	for (int i = 1; i <= n; i++) {
		int here = 0;
		int x = -A[i];

		for (int le = 0, ri = sz(stk) - 1; le <= ri;) {
			if (le == ri) {
				if (stk[le].get(x) > stk[here].get(x)) {
					here = le;
				}
				break;
			}
			int mid = (le + ri) / 2;
			if (stk[mid].get(x) > stk[mid + 1].get(x)) {
				here = mid;
				ri = mid - 1;
			}
			else {
				le = mid + 1;
			}
		}

		ret = max(ret, stk[here].get(x) + i * A[i] + pf[n] - pf[i]);

		stk.emplace_back(i, pf[i]);

		while (sz(stk) >= 3) {
			auto a = stk[sz(stk) - 3], b = stk[sz(stk) - 2], c = stk[sz(stk) - 1];
			if (a.cross(b) > b.cross(c)) {
				swap(stk[sz(stk) - 2], stk[sz(stk) - 1]);
				stk.pop_back();
			}
			else {
				break;
			}
		}
	}


	return ret;
}

signed main() {
	ios::sync_with_stdio(0);
	cin.tie(0);

	cin >> n;
	for (int i = 1; i <= n; i++) {
		cin >> A[i];
	}

	int a = solve();
	reverse(A + 1, A + n + 1);
	int b = solve();

	cout << a << '\n' << b << '\n';



	return 0;
}