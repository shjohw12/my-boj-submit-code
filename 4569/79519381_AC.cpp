#include <bits/stdc++.h>
using namespace std;

signed main() {
	ios::sync_with_stdio(0);
	cin.tie(0);

	while (1) {
		int n; cin>>n;

		if (n == 0) {
			break;
		}

		vector<int> a(n);
		for (auto &x : a) {
			cin>>x;
		}

		char ball = 'A';

		vector<char> h(20, '#');

		string res;

		for (int t=0, i=0; t<20; t++, i=(i+1)%(a.size())) {
			// cout<<t<<endl;
			// cout<<res<<endl;
			if (h[t] == '#') {
				res.push_back(ball);
				int nxt = t+a[i];
				if (nxt < 20) {
					if (h[nxt] != '#') {
						res = "CRASH";
						break;
					} else {
						h[nxt] = ball;
					}
				}
				++ball;
			} else {
				res.push_back(h[t]);
				int nxt = t+a[i];
				if (nxt < 20) {
					if (h[nxt] != '#') {
						res = "CRASH";
						break;
					} else {
						h[nxt] = h[t];
					}
				}
			}
		}

		cout<<res<<'\n';
	}

	return 0;
}