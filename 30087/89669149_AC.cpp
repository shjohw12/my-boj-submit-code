#include <bits/stdc++.h>
using namespace std;

const string a = "aieou";

int main()
{
	ios::sync_with_stdio(0);
	cin.tie(0);

	map<string, string> m;

	m.insert(pair<string, string>("Algorithm", "204"));
	m.insert(pair<string, string>("DataAnalysis", "207"));
	m.insert(pair<string, string>("ArtificialIntelligence", "302"));
	m.insert(pair<string, string>("CyberSecurity", "B101"));
	m.insert(pair<string, string>("Network", "303"));
	m.insert(pair<string, string>("Startup", "501"));
	m.insert(pair<string, string>("TestStrategy", "105"));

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