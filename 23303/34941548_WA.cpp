#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;







signed main() {
    ios::sync_with_stdio(0); cin.tie(0);


    string s; cin >> s;
    getline(cin, s);
    int n = sz(s);
    bool ok = 0;
    for (int i = 0; i < n - 1; i++) {
        if (s[i] == 'D' && s[i + 1] == '2') {
            ok = 1;
        }
        if (s[i] == 'd' && s[i + 1] == '2') {
            ok = 1;
        }
    }

    cout << (ok ? "D2" : "unrated") << '\n';






    return 0;
}