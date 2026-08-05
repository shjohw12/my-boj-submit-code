#include<iostream>
#include<vector>
#include<algorithm>
#include<set>
#define int long long
#define zmrl(x) (int)((x).size())
#define ahen(x) (x).begin(), (x).end()
#define pb push_back
#define fi first
#define se second
using namespace std;
using pii = pair<int, int>;
const int inf = 1LL << 8;

int getidx(int x, vector<int>& v) {
	return v[lower_bound(ahen(v), x) - v.begin()];
}

int getidx2(int x, vector<int>& v) {
	return v[upper_bound(ahen(v), x) - v.begin() - 1];
}

signed main() {
	ios_base::sync_with_stdio(false); cin.tie(NULL);
	int TC; cin >> TC;
	while (TC--) {
		int m, n, k; cin >> m >> n >> k;
		char code[5050], input[5050];
		cin >> code >> input;
		int arrpointer = 0, codepointer = 0, inputpointer = 0;
		vector<int> arr(m+5, 0);
		vector<int> le, ri;
		for (int i = 0; i < n; i++) {
			if (code[i] == '[') le.push_back(i);
			else if (code[i] == ']') ri.push_back(i);
		}
		int cnt = 0;
		vector<int> record;
		while (++cnt && codepointer < n) {
			if (cnt > 50000000) break;
			if (cnt > 49999000) record.push_back(codepointer);
			char cur = code[codepointer];
			bool flag = false;
			if (cur == '-') {
				arr[arrpointer] = (arr[arrpointer] - 1 + inf) % inf;
			}
			else if (cur == '+') {
				arr[arrpointer] = (arr[arrpointer] + 1) % inf;
			}
			else if (cur == '<') {
				arrpointer = (arrpointer - 1 + n) % n;
			}
			else if (cur == '>') {
				arrpointer = (arrpointer + 1) % n;
			}
			else if (cur == '[' && arr[arrpointer] == 0) {
				flag = true;
				codepointer = getidx(codepointer, ri);
			}
			else if (cur == ']' && arr[arrpointer] != 0) {
				flag = true;
				codepointer = getidx2(codepointer, le);
			}
			else if (cur == ',') {
				if (inputpointer == k) arr[arrpointer] = 255;
				else arr[arrpointer] = (int)(input[inputpointer++]);
			}
			if (!flag) codepointer++;
		}

		if (codepointer == n) {
			cout << "Terminates\n";
			continue;
		}
		set<int> s;
		for (int i = zmrl(record) - 1; i >= 0; i--) {
			if (s.count(record[i])) break;
			s.insert(record[i]);
		}

		cout << "Loops " << *s.begin() << ' ' << *prev(s.end()) << '\n';


	}
	
}