#include <bits/stdc++.h>

using namespace std;

vector<int> a;
vector<int> m;

int main() {
	int n;
	int sum;
	bool flag = true;
	cin >> n;
	vector<vector<int>> b;

	for (int i = 0; i < n; i++) {
		int num;
		cin >> num;
		a.push_back(num);
	}

	for (int i = 1; i * i <= n; i++) {
		if (n % i == 0) {
			m.push_back(i);
			if (i != n / i && i != 1) m.push_back(n / i);
		}
	}

	for (int k = 0; k < m.size(); k++) {
		flag = true;

		for (int i = 0; i < n; i += m[k]) {
			vector<int> temp;

			for (int j = i; j < i + m[k] && j < n; j++) {
				temp.push_back(a[j]);
			}

			sort(temp.begin(), temp.end());
			int cur_sum = temp.front() + temp.back();

			if (i > 0 && cur_sum != sum) {
				flag = false;
			}
			sum = cur_sum;
		}

        if (flag) {
            cout << 1;
            return 0;
        }
        
	}

	cout << 0;

	return 0;
}