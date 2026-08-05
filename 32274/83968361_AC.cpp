#include <bits/stdc++.h>
using namespace std;

int n;
vector<int> a;

int l_mi, l_ma, r_mi, r_ma;

vector<int> pre_mi;
vector<int> pre_ma;

void print(int op, int i, int j)
{
	cout << op << ' ' << i + 1 << ' ' << j + 1 << '\n';
}

int getcnt(int l, int r, vector<int> &v)
{
	if (l > r)
	{
		return 0;
	}

	int ret = v[r];

	if (l > 0)
	{
		ret -= v[l - 1];
	}

	return ret;
}

void Main(int testCase)
{
	cout << "Case #" << testCase + 1 << '\n';

	cin >> n;

	a.resize(n);

	for (auto &x : a)
	{
		cin >> x;
	}

	int mi = *min_element(a.begin(), a.end());
	int ma = *max_element(a.begin(), a.end());

	l_mi = l_ma = r_mi = r_ma = -1;

	pre_mi.resize(n);
	pre_ma.resize(n);

	fill(pre_mi.begin(), pre_mi.end(), 0);
	fill(pre_ma.begin(), pre_ma.end(), 0);

	for (int i = 0; i < n; i++)
	{
		if (a[i] == mi && l_mi == -1)
		{
			l_mi = i;
		}

		if (a[i] == ma && l_ma == -1)
		{
			l_ma = i;
		}

		pre_mi[i] = (i == 0 ? 0 : pre_mi[i - 1]) + (a[i] == mi);
		pre_ma[i] = (i == 0 ? 0 : pre_ma[i - 1]) + (a[i] == ma);
	}

	for (int i = n - 1; i >= 0; i--)
	{
		if (a[i] == mi && r_mi == -1)
		{
			r_mi = i;
		}

		if (a[i] == ma && r_ma == -1)
		{
			r_ma = i;
		}
	}

	int l = 0;
	while (l + 1 < n && a[l] == a[l + 1])
	{
		l += 1;
	}

	int r = n - 1;
	while (r - 1 >= 0 && a[r] == a[r - 1])
	{
		r -= 1;
	}

	if (l == n - 1)
	{
		cout << 0 << endl;
		return;
	}

	if (n % 2 == 0)
	{
		if (getcnt(0, n - 1, pre_mi) == n / 2 && getcnt(0, n - 1, pre_ma) == n / 2)
		{
			cout << 0 << endl;
			return;
		}
	}
	else
	{
		if (getcnt(0, n - 1, pre_mi) == n / 2 && getcnt(0, n - 1, pre_ma) == n - n / 2)
		{
			cout << 0 << endl;
			return;
		}

		if (getcnt(0, n - 1, pre_mi) == n - n / 2 && getcnt(0, n - 1, pre_ma) == n / 2)
		{
			cout << 0 << endl;
			return;
		}
	}

	// 한번에 가능한 경우

	// 왼쪽에서
	if ((l + 1) >= n / 2)
	{
		if (a[0] == mi)
		{
			cout << 1 << '\n';
			print(2, n / 2, n - 1);
			cout << flush;
			return;
		}
		else if (a[0] == ma)
		{
			cout << 1 << '\n';
			print(1, n / 2, n - 1);
			cout << flush;
			return;
		}
	}

	// 오른쪽에서

	if (n - r >= n / 2)
	{
		if (a[n - 1] == mi)
		{
			cout << 1 << '\n';
			print(2, 0, n - n / 2 - 1);
			cout << flush;
			return;
		}
		else if (a[n - 1] == ma)
		{
			cout << 1 << '\n';
			print(1, 0, n - n / 2 - 1);
			cout << flush;
			return;
		}
	}

	// 양쪽에서
	if ((l + 1) + (n - r) >= n / 2)
	{
		int L = l + 1;
		int R = r - 1;
		int cnt = R - L + 1;
		int left = (n - n / 2) - cnt;

		if (a[0] == mi && a[n - 1] == mi)
		{
			if (L >= left)
			{
				L -= left;
			}
			else
			{
				left -= L;
				L = 0;
				R += left;
			}

			cout << 1 << '\n';
			print(2, L, R);
			cout << flush;
			return;
		}
		else if (a[0] == ma && a[n - 1] == ma)
		{
			if (L >= left)
			{
				L -= left;
			}
			else
			{
				left -= L;
				L = 0;
				R += left;
			}

			cout << 1 << '\n';
			print(1, L, R);
			cout << flush;
			return;
		}
	}

	for (int i = 0; i < n; i++)
	{
		// 어떤 구간 [i, *] 을 잡아서 연산했을 때 반반이 딱 맞는 경우

		// 최소 연산

		for (int le = i, ri = n - 1; le <= ri;)
		{

			int mid = (le + ri) >> 1;

			int mi_cnt = getcnt(0, i - 1, pre_mi) + getcnt(mid + 1, n - 1, pre_mi);
			int ma_cnt = getcnt(0, i - 1, pre_ma) + getcnt(mid + 1, n - 1, pre_ma);

			if (n % 2 == 0)
			{
				if (ma_cnt < n / 2)
				{
					ri = mid - 1;
					continue;
				}
				else if (ma_cnt > n / 2)
				{
					le = mid + 1;
					continue;
				}
			}
			else
			{
				if (ma_cnt < n / 2)
				{
					ri = mid - 1;
					continue;
				}
				else if (ma_cnt > n - n / 2)
				{
					le = mid + 1;
					continue;
				}
			}

			int g = getcnt(i, mid, pre_mi);

			if (g >= 1)
			{
				mi_cnt += mid - i + 1;

				if (mi_cnt == n - ma_cnt)
				{
					cout << 1 << '\n';
					print(1, i, mid);
					cout << flush;
					return;
				}

				if (mi_cnt < n - ma_cnt)
				{
					le = mid + 1;
				}
				else
				{
					ri = mid - 1;
				}
			}
			else
			{
				le = mid + 1;
			}
		}

		// 최대 연산

		for (int le = i, ri = n - 1; le <= ri;)
		{
			int mid = (le + ri) >> 1;

			int mi_cnt = getcnt(0, i - 1, pre_mi) + getcnt(mid + 1, n - 1, pre_mi);
			int ma_cnt = getcnt(0, i - 1, pre_ma) + getcnt(mid + 1, n - 1, pre_ma);

			if (n % 2 == 0)
			{
				if (mi_cnt < n / 2)
				{
					ri = mid - 1;
					continue;
				}
				else if (mi_cnt > n / 2)
				{
					le = mid + 1;
					continue;
				}
			}
			else
			{
				if (mi_cnt < n / 2)
				{
					ri = mid - 1;
					continue;
				}
				else if (mi_cnt > n - n / 2)
				{
					le = mid + 1;
					continue;
				}
			}

			int g = getcnt(i, mid, pre_ma);

			if (g >= 1)
			{
				ma_cnt += mid - i + 1;

				if (ma_cnt == n - mi_cnt)
				{
					cout << 1 << '\n';
					print(2, i, mid);
					cout << flush;
					return;
				}

				if (ma_cnt < n - mi_cnt)
				{
					le = mid + 1;
				}
				else
				{
					ri = mid - 1;
				}
			}
			else
			{
				le = mid + 1;
			}
		}
	}

	// 2번에 가능한 경우

	cout << 2 << '\n';

	// 왼쪽 절반에 같이 있는 경우

	if (l_mi + 1 <= n / 2 && l_ma + 1 <= n / 2)
	{
		if (l_mi < l_ma)
		{
			print(2, l_ma, n - 1);
			print(1, 0, n / 2 - 1);
			cout << flush;
		}
		else
		{
			print(1, l_mi, n - 1);
			print(2, 0, n / 2 - 1);
			cout << flush;
		}

		return;
	}

	if (n % 2 != 0 && l_mi + 1 <= n / 2 + 1 && l_ma + 1 <= n / 2 + 1)
	{
		if (l_mi < l_ma)
		{
			print(2, l_ma, n - 1);
			print(1, 0, n / 2);
			cout << flush;
		}
		else
		{
			print(1, l_mi, n - 1);
			print(2, 0, n / 2);
			cout << flush;
		}

		return;
	}

	// 오른쪽 절반에 같이 있는 경우

	if ((n - r_mi) <= n / 2 && (n - r_ma) <= n / 2)
	{
		if (r_mi < r_ma)
		{
			print(1, 0, r_mi);
			print(2, n - n / 2, n - 1);
			cout << flush;
		}
		else
		{
			print(2, 0, r_ma);
			print(1, n - n / 2, n - 1);
			cout << flush;
		}

		return;
	}

	if (n % 2 != 0 && (n - r_mi) <= n / 2 + 1 && (n - r_ma) <= n / 2 + 1)
	{
		if (r_mi < r_ma)
		{
			print(1, 0, r_mi);
			print(2, n - (n / 2 + 1), n - 1);
			cout << flush;
		}
		else
		{
			print(2, 0, r_ma);
			print(1, n - (n / 2 + 1), n - 1);
			cout << flush;
		}

		return;
	}

	// 따로 있는 경우

	if (l_mi + 1 <= n / 2 && r_ma + 1 >= n / 2 + 1)
	{
		print(1, 0, n / 2 - 1);
		print(2, n / 2, n - 1);
		cout << flush;
		return;
	}

	if (l_ma + 1 <= n / 2 && r_mi + 1 >= n / 2 + 1)
	{
		print(2, 0, n / 2 - 1);
		print(1, n / 2, n - 1);
		cout << flush;
		return;
	}

	if (n % 2 != 0 && l_mi + 1 <= n / 2 + 1 && r_ma + 1 >= n / 2 + 2)
	{
		print(1, 0, n / 2);
		print(2, n / 2 + 1, n - 1);
		cout << flush;
		return;
	}

	if (l_ma + 1 <= n / 2 + 1 && r_mi + 1 >= n / 2 + 2)
	{
		print(2, 0, n / 2);
		print(1, n / 2 + 1, n - 1);
		cout << flush;
		return;
	}

	print(1, 1, 1);
	print(1, 1, 1);
	cout << flush;

	// flush!
}

int main()
{
	ios::sync_with_stdio(0);
	cin.tie(0);

	int TestCase;
	cin >> TestCase;

	for (int testCase = 0; testCase < TestCase; testCase++)
	{
		Main(testCase);
	}

	return 0;
}