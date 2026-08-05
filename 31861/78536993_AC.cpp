#include <bits/stdc++.h>
using namespace std;

int dp[1010][26];

const int mod = (int)1e9 + 7;

signed main()
{
	ios::sync_with_stdio(0);
	cin.tie(0);

	int n, m;
	cin >> n >> m;

	for (int i = 0; i < 26; i++)
	{
		dp[0][i] = 1;
	}

	for (int i = 0; i < m - 1; i++)
	{
		for (int j = 0; j < 26; j++)
		{
			for (int k = 0; k < 26; k++)
			{
				if (abs(j - k) >= n)
				{
					dp[i + 1][k] += dp[i][j];
					dp[i + 1][k] %= mod;
				}
			}
		}
	}

	int res = 0;

	for (int i = 0; i < 26; i++)
	{
		res += dp[m - 1][i];
		res %= mod;
	}

	cout << res << '\n';

	return 0;
}