#include <bits/stdc++.h>
using namespace std;

char query(int l, int r)
{
	cout << "AK " << l << ' ' << r << endl;
	char x;
	cin >> x;
	return x;
}

void submit(int a, int b)
{
	cout << "! " << a << ' ' << b << endl;
}

int solve(int L, int R)
{
	// [L,R]에 하나가 있음이 보장될 떄 이분탐색을 통해 찾음

	if (L == R)
	{
		return L;
	}

	int mid = (L + R) / 2;
	char x = query(L, mid);
	if (x == 'O')
	{
		return solve(L, mid);
	}

	return solve(mid + 1, R);
}

signed main()
{
	ios::sync_with_stdio(0);
	cin.tie(0);

	int T;
	cin >> T;

	while (T--)
	{
		int N;
		cin >> N;

		int l = 1;
		int r = (N + 1) / 2;

		char x = query(l, r);
		if (x == 'O')
		{
			int a = solve(l, r);
			int b = solve(r + 1, N);
			submit(a, b);
			continue;
		}

		++l;
		++r;

		int a = -1, b = -1;
		while (r <= N - 1)
		{
			x = query(l, r);
			if (x == 'O')
			{
				// l-1 또는 r에 존재

				x = query(r, r);

				if (x == 'O')
				{
					// r, [r+1, N]에 존재
					a = r;
					b = solve(r + 1, N);
				}
				else
				{
					// l-1, [l, (N + 1) / 2]에 존재
					a = l - 1;
					b = solve(l, (N + 1) / 2);
				}
				break;
			}
			++l;
			++r;
		}

		if (a == -1)
		{
			a = (N + 1) / 2 - 1;
			b = (N + 1) / 2;
		}

		submit(a, b);
	}

	return 0;
}