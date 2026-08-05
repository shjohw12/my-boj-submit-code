#include<bits/stdc++.h>
#define all(x) (x).begin(),(x).end()
using namespace std;


int main() {
	
	while (1) {
		int n; cin >> n;
		if (n == 0) {
			break;
		}

		for (int i = 1;; i++) {
			auto s = to_string(i);
			bool ok = true;
			for (char j = '0'; j <= '9'; j++) {
				if (count(all(s), j) >= 2) {
					ok = false;
					break;
				}
			}
			if (ok) {
				--n;
				if (n == 0) {
					cout << i << '\n';
					break;
				}
			}

		}

	}

	return 0;
}