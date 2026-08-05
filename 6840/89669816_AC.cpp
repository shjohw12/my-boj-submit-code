#include <bits/stdc++.h>
using namespace std;

const string a = "aieou";

int main()
{
	ios::sync_with_stdio(0);
	cin.tie(0);

	vector<int> v(3);

	for (auto &x : v)
	{
		cin >> x;
	}
	sort(v.begin(), v.end());

	cout << v[1] << '\n';

	return 0;
}