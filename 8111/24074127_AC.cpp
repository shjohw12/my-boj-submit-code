#include<bits/stdc++.h>
#define int long long
#define zmrl(x) (int)((x).size())
#define ahen(x) (x).begin(),(x).end()
#define pb push_back
#define mp make_pair
#define fi first
#define se second
using namespace std;
using pii = pair<int,int>;

int pw(int exp, int mod) {
    if (exp==1) return 10%mod;
    int p=pw(exp>>1, mod);
    if (exp&1) return p*p%mod*10%mod;
    return p*p%mod;
}

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int TC; cin>>TC;
    for (int tc=1; tc<=TC; tc++) {
        int n; cin>>n;
        if (n==1) {
            cout<<1<<'\n';
            continue;
        }
        vector<string> dp(n);
        dp[1]="1";
        vector<int> v;
        v.pb(1);
        for (int i=2; i<=100&&!zmrl(dp[0]); i++) {
            int r = pw(i-1, n);
            vector<int> tmp;
            if (!zmrl(dp[r])) {
                dp[r].pb('1');
                for (int j=1; j<i; j++) dp[r].pb('0');
                tmp.pb(r);
            }
            for (auto &cur: v) {
                if (!zmrl(dp[(r+cur)%n])) {
                    dp[(r+cur)%n].pb('1');
                    for (int j=1; j<i-zmrl(dp[cur]); j++) dp[(r+cur)%n].pb('0');
                    dp[(r+cur)%n]+=dp[cur];
                    tmp.pb((r+cur)%n);
                }
            }
            for (auto &cur: tmp) v.pb(cur);
        }
        cout<<(zmrl(dp[0])?dp[0]:"BRAK")<<'\n';
    }
    return 0;
}