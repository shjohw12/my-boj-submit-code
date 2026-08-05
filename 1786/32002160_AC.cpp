#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;


int fail[1001001];


signed main() {
    ios::sync_with_stdio(0); cin.tie(0);


    string s, t;
    getline(cin, s);
    getline(cin, t);

    int n = sz(s), m = sz(t);

    for (int i = 1, j = 0; i < m; i++) {
        while (j && t[i] != t[j]) j = fail[j - 1];
        if (t[i] == t[j]) ++j;
        fail[i] = j;
    }

    vector<int> res;

    for (int i = 0, j = 0; i < n; i++) {
        while (j && s[i] != t[j]) j = fail[j - 1];
        if (s[i] == t[j]) {
            if (j == m - 1) {
                j = fail[j];
                res.push_back(i - m + 2);
            }
            else ++j;
        }
    }

    cout << sz(res) << '\n';
    for (auto i : res) cout << i << '\n';


    return 0;
}