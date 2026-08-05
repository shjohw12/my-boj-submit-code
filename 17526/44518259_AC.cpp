#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 1e18;

int D[100100];
int P[100100];
int V[100100];

struct Line {
	int a, b;
	Line(int a, int b) : a(a), b(b) {}
	int get(int x) {
		return a * x + b;
	}
	double cross(Line O) {
		return (b - O.b) / double(O.a - a);
	}
};

signed main() {
	ios::sync_with_stdio(0);
	cin.tie(0);

	int n; cin >> n;
	for (int i = 1; i < n; i++) {
		cin >> D[i];
		D[i] += D[i - 1];
	}

	for (int i = 1; i < n; i++) {
		cin >> P[i] >> V[i];
	}

	vector<Line> stk;
	stk.emplace_back(D[n - 1], 0);

	for (int i = n - 1; i >= 1; i--) {
		int here = 0;
		int x = V[i];
		for (int le = 0, ri = sz(stk) - 1; le <= ri;) {
			if (le == ri) {
				if (stk[le].get(x) < stk[here].get(x)) {
					here = le;
				}
				break;
			}


			int mid = (le + ri) / 2;

			if (stk[mid].get(x) < stk[mid + 1].get(x)) {
				here = mid;
				ri = mid - 1;
			}
			else {
				le = mid + 1;
			}
		}

		int dp = P[i] - V[i] * D[i - 1] + stk[here].get(x);
		if (i == 1) {
			cout << dp << '\n';
		}
		else {
			stk.emplace_back(D[i - 1], dp);
		}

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






	return 0;
}