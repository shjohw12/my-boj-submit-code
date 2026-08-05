#include<bits/stdc++.h>
#define int long long
#define zmrl(x) signed((x).size())
#define ahen(x) (x).begin(),(x).end()
#define pb push_back
#define mp make_pair
#define fi first
#define se second
using namespace std;
using pii = pair<int,int>;
const int mod = 1<<8;

signed main() {
	ios_base::sync_with_stdio(false); cin.tie(NULL);
	int TC; cin >> TC;
    char code[5050], input[5050];
	int ltor[5050], rtol[5050];
	while (TC--) {
		int m, n, k; cin >> m >> n >> k;
		cin >> code >> input;
		int arrpointer = 0, codepointer = 0, inputpointer = 0;
		vector<int> arr(m+5, 0);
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
		int res = 0;
		while (codepointer < n) {
			char cur = code[codepointer];
			if (cur == '-') {
				arr[arrpointer] = (arr[arrpointer] - 1 + mod) % mod;
			}
			else if (cur == '+') {
				arr[arrpointer] = (arr[arrpointer] + 1) % mod;
			}
			else if (cur == '<') {
				arrpointer = (arrpointer - 1 + m) % m;
			}
			else if (cur == '>') {
				arrpointer = (arrpointer + 1) % m;
			}
			else if (cur == '[' && arr[arrpointer] == 0) {
				codepointer = ltor[codepointer];
			}
			else if (cur == ']' && arr[arrpointer] != 0) {
				codepointer = rtol[codepointer];
			}
			else if (cur == ',') {
				if (inputpointer == k) arr[arrpointer] = 255;
				else arr[arrpointer] = (int)(input[inputpointer++]);
			}
			++cnt;
			++codepointer;
			if (cnt >= 50000000) {
				res = max(res, codepointer);
			}
			if (cnt >= 100000010) break;
		}
		if (codepointer == n) {
			cout << "Terminates\n";
			continue;
		}
		cout << "Loops " << rtol[res] << ' ' << res << '\n';
	}
}