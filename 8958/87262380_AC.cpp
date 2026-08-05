#include <bits/stdc++.h>

using namespace std;

int main()
{

	int n;
	string s;

	cin >> n;

	for (int i = 0; i < n; i++)
	{
		cin >> s;
		// int flag = 0; // O를 만났는지 여부
		int sum = 0; // 점수 총합
		int num = 0; // 연속된 O ?

		for (int j = 0; j < s.size(); j++)
		{
			if (s[j] == 'O')
			{
				num += 1;
				sum += num;
			}
			if (s[j] == 'X')
			{
				num = 0;
			}
		}

		cout << sum << "\n";
	}

	return 0;
}