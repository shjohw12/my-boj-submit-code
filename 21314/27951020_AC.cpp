#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
#define pb push_back
#define x first
#define y second
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

string s;
string dp[3030][2];

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);
    cin>>s;
    int n = sz(s);
    dp[n-1][0] = dp[n-1][1] = s[n-1] == 'M' ? "1" : "5";

    for (int i=n-2; ~i; i--) {
        dp[i][0] = dp[i][1] = s[i] == 'M' ? "1" : "5";
        dp[i][0] += dp[i+1][0];
        dp[i][1] += dp[i+1][1];
        string t(1, '1');
        int j = i+1;
        for (; j<n&&s[i]!='K'; j++) {
            if (s[j] == 'K') {
                dp[i][0] = t + dp[j][0];
                t.pb('0');
                reverse(all(t));
                t.pop_back();
                t.pb('5');
                reverse(all(t));
                dp[i][1] = t + dp[j+1][1];
                break;
            }
            t.pb('0');
        }
        if (j==n) dp[i][0] = t;
    }

    cout<<dp[0][1]<<'\n'<<dp[0][0]<<'\n';
    return 0;
}