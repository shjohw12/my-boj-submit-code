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
    cout<<fixed;
    cout.precision(4);
    map<string, int> mp;
    int cnt = 0;
    while (1) {
        string s;
        getline(cin, s);
        if (cin.eof()) break;
        cnt++;
        mp[s]++;
    }
    for (auto &cur : mp) {
        cout << cur.fi << ' ' << cur.se/double(cnt)*(100) << '\n';
    }
    return 0;
}