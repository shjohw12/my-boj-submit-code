#include <bits/stdc++.h>
#define int long long
#define zmrl(x) (int)((x).size())
#define ahen(x) (x).begin(), (x).end()
#define pb push_back
#define fi first
#define se second
using namespace std;
using pii = pair<int, int>;

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int TC; cin>>TC;
    for (int tc=1; tc<=TC; tc++) {
        string s; cin>>s;
        int st = 0;
        bool flag = true;
        for (auto &cur : s) {
            if (cur == '(') st++;
            else {
                if (st) st--;
                else {
                    flag = false;
                    break;
                }
            }
        }
        cout << (!flag || st ? "NO" : "YES") << '\n';
    }
    return 0;
}