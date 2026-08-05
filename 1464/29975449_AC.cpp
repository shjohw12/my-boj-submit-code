#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

using P = pair<char,int>;

P table[15][10010];
string s;

P rmq(int le, int ri) {
    int lg = __lg(ri-le);
    return min(table[lg][le], table[lg][ri - (1<<lg) + 1]);
}

string solve(int le, int ri) {
    if (le > ri) return "";
    if (le == ri) {
        string ret;
        ret.push_back(s[le]);
        return ret;
    }

    P mn = rmq(le, ri);
    mn.second = -mn.second;

    return mn.first + solve(le, mn.second - 1) + (mn.second == ri ? "" : s.substr(mn.second + 1, ri - mn.second));
}

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    cin>>s;

    int n = sz(s);

    for (int i=0; i<n; i++) {
        table[0][i] = P(s[i], -i);
    }

    for (int i=1; i<=__lg(n); i++) {
        for (int j=0; j<n; j++) {
            table[i][j] = table[i-1][j];
            if (j + (1<<i-1) < n) table[i][j] = min(table[i][j], table[i-1][j + (1<<i-1)]);
        }
    }

    cout<<solve(0, n-1)<<'\n';

    return 0;
}