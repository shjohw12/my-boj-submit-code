#include <bits/stdc++.h>

using namespace std;

bool cmp(pair<string, int> a, pair<string, int> b) {
	if (a.second == b.second) {
        if (a.first.size() == b.first.size()) {
			return a.first < b.first;
		}
        return a.first.size() > b.first.size();
	}
	else return a.second > b.second;
}

int main() {
	cin.tie(0);
	ios::sync_with_stdio(0);

	int n, m;
	map<string, int> mp;
	vector<pair<string, int>> word;
	cin >> n >> m;

	while (n--) {
		string s;
		cin >> s;

		if (s.size() >= m) {
			mp[s]++;
		}
	}

	// 맵 -> 벡터 안된다고
	for (auto x : mp) {
		word.push_back(x);
	}

	sort(word.begin(), word.end(), cmp);

	for (auto x : word) {
		cout << x.first << "\n";
	}

	return 0;
}