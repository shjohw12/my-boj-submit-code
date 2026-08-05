#include <bits/stdc++.h>
#define int ll
using namespace std;
using ll = long long;

signed main()
{
	ios::sync_with_stdio(0);
	cin.tie(0);

	int n, k;
	cin >> n >> k;

	string S;
	cin >> S;

	int score = 0;

	// string T = "23E";
	// sort((T).begin(), (T).end());
	// cout << T << endl;

	int _23 = 0;
	int _2e = 0;
	int _33 = 0;
	int _ee = 0;

	for (int i = 0, j = n - 1; i < j; i++, j--)
	{
		char s = S[i];
		char t = S[j];
		if (s > t)
		{
			swap(s, t);
		}

		// cout << s << ' ' << t << endl;

		if (s == t)
		{
			if (s == '2')
			{
				score++;
			}
			else if (s == '3')
			{
				_33++;
			}
			else
			{
				_ee++;
			}
		}
		else
		{
			if (s == '3' && t == 'E')
			{
				score++;
			}
			else if (t == '3')
			{
				++_23;
			}
			else
			{
				++_2e;
			}
		}
	}

	for (int i = 0; i <= k; i++)
	{
		cout << 2 * score << "\n";

		if (_23 && _2e)
		{
			_23--;
			_2e--;
			score += 2;
		}
		else if (_33 && _ee)
		{
			_33--;
			_ee--;
			score += 2;
		}
		else
		{
			if (_2e && _33)
			{
				if (_23 > 1 && _ee)
				{
					_23--;
					_ee--;
					_2e++;
					score++;
				}
				else
				{
					_2e--;
					_33--;
					_23++;
					score++;
				}
			}
			else if (_23 && _ee)
			{
				_23--;
				_ee--;
				_2e++;
				score++;
			}
			else if (_2e > 1)
			{
				_2e -= 2;
				_ee++;
				score++;
			}
			else if (_23 > 1)
			{
				_23 -= 2;
				_33++;
				score++;
			}
		}
	}

	return 0;
}