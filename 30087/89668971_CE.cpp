#include <bits/stdc++.h>
using namespace std;

const string a = "aieou";

int main()
{
	ios::sync_with_stdio(0);
	cin.tie(0);

	map<string, int> m;

	m.insert("Algorithm", 204);
	m.insert("DataAnalysis", 207);
	m.insert("ArtificialIntelligence", 302);
	m.insert("CyberSecurity", B101);
	m.insert("Network", 303);
	m.insert("Startup", 501);
	m.insert("TestStrategy", 105);

	int n;
	cin >> n;

	while (n--)
	{
		string s;
		cin >> s;
		cout << m[s] << '\n';
	}

	return 0;
}