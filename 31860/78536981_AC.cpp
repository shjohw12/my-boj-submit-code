#include <bits/stdc++.h>
using namespace std;

signed main()
{
	ios::sync_with_stdio(0);
	cin.tie(0);

	int n, m, k;
	cin >> n >> m >> k;

	priority_queue<int> pq;

	for (int i = 0; i < n; i++)
	{
		int a;
		cin >> a;
		pq.push(a);
	}

	int y = 0;

	vector<int> res;

	while (pq.top() > k)
	{
		int top = pq.top();
		pq.pop();

		y = y / 2 + top;

		res.push_back(y);
		pq.push(top - m);
	}

	cout << res.size() << '\n';

	for (auto x : res)
	{
		cout << x << '\n';
	}

	return 0;
}
