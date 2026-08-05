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

int dp[85][10];

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    for (int i=0; i<10; i++) dp[1][i] = 1;
    for (int i=2; i<=80; i++) {
        for (int j=0; j<10; j++) {
            for (int k=j; k<10; k++) {
                dp[i][j] += dp[i-1][k];
            }
        }
    }

    int TC; cin>>TC;
    string s;
    for (int tc=1; tc<=TC; tc++) {
        cin>>s;
        int n = sz(s);
        int yes = 1;
        for (int i=1; i<n; i++) {
            if (s[i] < s[i-1]) {
                yes = 0;
                break;
            }
        }
        if (!yes) {
            cout<<-1<<'\n';
            continue;
        }
        int res = 0;
        int prv = 0;
        for (int i=n; i; i--) {
            int cur = s[n-i] - '0';
            for (int j=prv; j<cur; j++) {
                res += dp[i][j];
            }
            prv = cur;
        }
        cout<<res<<'\n';
    }
    return 0;
}