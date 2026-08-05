#include <bits/stdc++.h>
using namespace std;

int main()
{
	ios::sync_with_stdio(0);
	cin.tie(0);

	int a;
	cin >> a;

	if (620 <= a)
	{
		cout << "Red";
	}
	else if (590 <= a)
	{
		cout << "Orange";
	}
	else if (570 <= a)
	{
		cout << "Yellow";
	}
	else if (495 <= a)
	{
		cout << "Green";
	}
	else if (450 <= a)
	{
		cout << "Blue";
	}
	else if (425 <= a)
	{
		cout << "Indigo";
	}
	else
	{
		cout << "Violet";
	}

	return 0;
}