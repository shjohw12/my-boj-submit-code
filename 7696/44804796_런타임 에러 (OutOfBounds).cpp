#include<bits/stdc++.h>
#define all(x) (x).begin(),(x).end()
using namespace std;


vector<int> v;
string vv;

void solve(int idx, int cnt) {
	if (cnt == 0) {
		
		do {
			if (vv[0] != '0') {
				v.push_back(stoll(vv));
			}
		} while (next_permutation(vv.begin(), vv.end()));

		return; 
	}

	for (int i = idx; i < 10; i++) {
		vv.push_back('0' + i);
		solve(i + 1, cnt - 1);
		vv.pop_back();
	}
}

int main() {
	
	for (int i = 1; i<=6; i++) {
		solve(0, i);

		if (int(v.size()) > 1e6) {
			break;
		}
	}


	sort(all(v));

	while (1) {
		int n; cin >> n;
		if (n == 0) {
			break;
		}

		cout << v[n - 1] << '\n';



	}

	return 0;
}