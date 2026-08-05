#include <bits/stdc++.h>
using namespace std;

char grid[1010][1010];
int hp[1010][1010];

const int dx[] = {-1, 0, 0, 1};
const int dy[] = {0, -1, 1, 0};

struct q
{
	int x, y, d, h;
};

signed main()
{
	ios::sync_with_stdio(0);
	cin.tie(0);

	int n, m;
	cin >> n >> m;

	for (int i = 0; i < n; i++)
	{
		cin >> grid[i];
	}

	queue<q> que;

	auto valid = [&](int x, int y)
	{
		return 0 <= x && x < n && 0 <= y && y < m;
	};

	for (int i = 0; i < n; i++)
	{
		for (int j = 0; j < m; j++)
		{
			if (grid[i][j] == '@')
			{
				for (int d = 0; d < 4; d++)
				{
					if (!valid(i + dx[d], j + dy[d]))
					{
						continue;
					}
					que.push({i + dx[d], j + dy[d], d, 1});
				}
			}
			else if (grid[i][j] == '*')
			{
				hp[i][j] = 1;
			}
			else if (grid[i][j] == '#')
			{
				hp[i][j] = 2;
			}
		}
	}

	while (!que.empty())
	{
		auto [x, y, d, h] = que.front();
		que.pop();

		if (grid[x][y] == '|')
		{
			continue;
		}

		if (h == 1 && valid(x + dx[d], y + dy[d]))
		{
			que.push({x + dx[d], y + dy[d], d, 0});
		}

		if (hp[x][y] == -1)
		{
			continue;
		}

		--hp[x][y];

		if (hp[x][y] == 0)
		{
			for (int dd = 0; dd < 4; dd++)
			{
				if (!valid(x + dx[dd], y + dy[dd]))
				{
					continue;
				}
				que.push({x + dx[dd], y + dy[dd], dd, 0});
			}
		}
	}

	int de = 0, ude = 0;

	for (int i = 0; i < n; i++)
	{
		for (int j = 0; j < m; j++)
		{
			if (grid[i][j] == '*' || grid[i][j] == '#')
			{
				if (hp[i][j] <= 0)
				{
					de++;
				}
				else
				{
					ude++;
				}
			}
		}
	}

	cout << de << ' ' << ude << '\n';

	return 0;
}