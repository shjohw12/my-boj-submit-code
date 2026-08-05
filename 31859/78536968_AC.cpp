#include <bits/stdc++.h>
using namespace std;

signed main()
{
	ios::sync_with_stdio(0);
	cin.tie(0);

	int n;
	string s;
	cin >> n >> s;

	vector<char> vis(26);

	string t;

	int cnt = 0;

	for (auto x : s)
	{
		int i = x - 'a';
		if (!vis[i])
		{
			vis[i] = true;
			t.push_back(x);
		}
		else
		{
			cnt++;
		}
	}

	string tt = to_string(1906 + n) + t + to_string(4 + cnt);

	reverse(tt.begin(), tt.end());

	cout << "smupc_" + tt << '\n';

	return 0;
}