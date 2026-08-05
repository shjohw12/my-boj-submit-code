#include<iostream>
#include<vector>
#include<algorithm>
#include<set>
#include<stack>
#define int long long
#define zmrl(x) (int)((x).size())
#define ahen(x) (x).begin(), (x).end()
#define pb push_back
#define fi first
#define se second
using namespace std;
using pii = pair<int, int>;
const int inf = 1LL << 8;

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
		int ltor[5050], rtol[5050];
		stack<int> st;
		for (int i = 0; i < n; i++) {
			if (code[i] == '[') st.push(i);
			else if (code[i] == ']') {
				rtol[i] = st.top();
				ltor[st.top()] = i;
				st.pop();
			}
		}
		int cnt = 0;
		set<int> s;
		while (++cnt && codepointer < n) {
			if (cnt > 100000000) break;
			if (cnt > 50000000) s.insert(codepointer);
			char cur = code[codepointer];
			bool flag = false;
			if (cur == '-') {
				arr[arrpointer] = (arr[arrpointer] - 1 + inf) % inf;
			}
			else if (cur == '+') {
				arr[arrpointer] = (arr[arrpointer] + 1) % inf;
			}
			else if (cur == '<') {
				arrpointer = (arrpointer - 1 + m) % m;
			}
			else if (cur == '>') {
				arrpointer = (arrpointer + 1) % m;
			}
			else if (cur == '[' && arr[arrpointer] == 0) {
				flag = true;
				codepointer = ltor[codepointer];
			}
			else if (cur == ']' && arr[arrpointer] != 0) {
				flag = true;
				codepointer = rtol[codepointer];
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

		cout << "Loops " << *s.begin() << ' ' << *prev(s.end()) << '\n';


	}
	
}