#include <bits/stdc++.h>
#define int ll
using namespace std;

using ll = long long;

int n;
int tree[2 * 1001001];

int get(int l, int r)
{
	l += n;
	r += n;

	int ret = 0;

	while (l <= r)
	{
		if (l & 1)
		{
			ret += tree[l++];
		}
		if (~r & 1)
		{
			ret += tree[r--];
		}

		l /= 2;
		r /= 2;
	}

	return ret;
}

void update(int x, int v)
{
	x += n;
	tree[x] = v;

	x /= 2;
	while (x > 0)
	{
		tree[x] = tree[2 * x] + tree[2 * x + 1];
		x /= 2;
	}
}

void Main(int testCase)
{
	int m, k;
	cin >> n >> m >> k;

	for (int i = n; i < n + n; i++)
	{
		cin >> tree[i];
	}

	for (int i = n - 1; i > 0; i--)
	{
		tree[i] = tree[2 * i] + tree[2 * i + 1];
	}

	m += k;

	while (m--)
	{
		int t;
		cin >> t;

		int b, c;
		cin >> b >> c;

		if (t == 1)
		{
			--b;
			update(b, c);
		}
		else
		{
			--b, --c;
			cout << get(b, c) << '\n';
		}
	}
}

signed main()
{
	ios::sync_with_stdio(0);
	cin.tie(0);

	int TestCase = 1;
	// cin >> TestCase;

	for (int testCase = 0; testCase < TestCase; testCase++)
	{
		Main(testCase);
	}

	return 0;
}