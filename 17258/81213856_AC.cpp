#include <bits/stdc++.h>
using namespace std;

int st[303];
int en[303];
int inone[303];

// [i][j][k] : 시각 i 까지 왔을 때, j명 남고, 현재 들어간 인원이 k명
int dp[303][303][303];

signed main()
{
	ios::sync_with_stdio(0);
	cin.tie(0);

	int n, m, K, t;
	cin >> n >> m >> K >> t;

	for (int i = 0; i < m; i++)
	{
		int a, b;
		cin >> a >> b;
		st[i] = a;
		en[i] = b - 1;
	}

	for (int i = 1; i <= n; i++)
	{
		for (int j = 0; j < m; j++)
		{
			if (st[j] <= i && i <= en[j])
			{
				++inone[i];
			}
		}
	}

	memset(dp, -1, sizeof(dp));

	dp[0][K][0] = 0;

	for (int i = 0; i <= n - 1; i++)
	{
		for (int j = K; j >= 0; j--)
		{

			for (int k = 0; k <= K; k++)
			{
				if (dp[i][j][k] == -1)
				{
					continue;
				}

				if (inone[i + 1] >= t)
				{
					dp[i + 1][j][0] = max(dp[i + 1][j][0], dp[i][j][k] + 1);
				}
				else if (inone[i + 1] + k >= t)
				{
					dp[i + 1][j][k] = max(dp[i + 1][j][k], dp[i][j][k] + 1);
				}
				else
				{
					// 투입 안 함
					dp[i + 1][j][k] = max(dp[i + 1][j][k], dp[i][j][k]);

					// 투입
					if (t - (inone[i + 1] + k) <= j)
					{
						dp[i + 1][j - (t - (inone[i + 1] + k))][k + (t - (inone[i + 1] + k))] = max(dp[i + 1][j - (t - (inone[i + 1] + k))][k + (t - (inone[i + 1] + k))], dp[i][j][k] + 1);
					}
				}
			}
		}
	}

	int res = 0;

	for (int j = K; j >= 0; j--)
	{

		for (int k = 0; k <= K; k++)
		{
			res = max(res, dp[n][j][k]);
		}
	}

	cout << res << '\n';

	return 0;
}
