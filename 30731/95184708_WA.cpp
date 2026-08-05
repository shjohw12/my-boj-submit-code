#include <bits/stdc++.h>
using namespace std;
 
vector<vector<int>> dp;
vector<vector<int>> track;
vector<int> erase;
 
int main()
{
	ios::sync_with_stdio(0);
	cin.tie(0);
 
	string s, t;
	cin >> s >> t;
 
	int N = s.size();
	int M = t.size();
 
	dp.resize(N);
	track.resize(N);
	for (auto &d : dp)
	{
		d.resize(M);
	}
	
	for (auto &d : track)
	{
		d.resize(M, -1);
	}
 
 
	for (int j = 0; j < M; j++)
	{
		for (int i = 0; i < N; i++)
		{
			if (s[i] == t[j])
			{
				dp[i][j] = (i == 0 ? 0 : dp[i - 1][j]) + 1;
 
				if (j == 0) {
					track[i][j] = i;
				}
 
				if (j != 0)
				{
					int prv = i == 0 ? 0 : dp[i - 1][j - 1];
					
					if (dp[i][j] < prv) {
						track[i][j] = i;
					} else {
						track[i][j] = i == 0 ? -1 : track[i-1][j-1];
                        dp[i][j] = prv;
					}
				}
			}
			else
			{
				dp[i][j] = i == 0 ? 0 : dp[i - 1][j]; // modified
				track[i][j] = i == 0 ? -1 : track[i-1][j];
			}
		}
	}
	
	erase.resize(N);
	
	int i = N-1;
	
	for (int j=M-1; j>=0; j--) {
		
		while (i>=0 && track[i][j] >= 0) {
			erase[track[i][j]] = 1;
			i = track[i][j] -1;
		}
	}
	
	for (i=0; i<N; i++) {
		if (erase[i]) {
			continue;
		}
		cout<<s[i];
	}
	
	cout<<'\n';
	
}
