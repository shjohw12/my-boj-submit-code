#include <bits/stdc++.h>

using namespace std;

int main() {
	
	int n;
	int temp = 1;
	vector<char> answer;
	stack<int> stk;

	cin >> n;

	for (int i = 0; i < n; i++) {
		int num;
		cin >> num;

		if (num >= temp) {
			while (temp <= num) {
				stk.push(temp);
				answer.push_back('+');
				temp++;
			}
		}

		if (num == stk.top()) {
			stk.pop();
			answer.push_back('-');
		}

		else {
			cout << "NO";
			return 0;
		}
	}

	for (auto x : answer) {
		cout << x << "\n";
	}

	return 0;
}