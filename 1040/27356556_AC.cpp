#include<bits/stdc++.h>
#define int long long
#define double long double
#define sz(x) (int)(x).size()
#define all(x) (x).begin(),(x).end()
#define pb push_back
#define x first
#define y second
using namespace std;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

string dp[25][1<<10];

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);
    cout<<fixed<<setprecision(10);
    string s; int k; cin>>s>>k;
    int cnt = 0;
    for (int i='0'; i<='9'; i++) {
        cnt += !!count(all(s), i);
    }
    if (cnt == k) {
        cout<<s<<'\n';
        return 0;
    }
    int n = sz(s);
    for (int i=s.back()-'0'+1; i<=9; i++) {
        dp[1][1<<i].pb('0'+i);
    }
    for (int i=2; i<=max(k,n+1); i++) {
        if (n-i >= 0) {
            int cur = s[n-i] - '0';
            for (int j=1; j<1<<10; j++) {
                if (sz(dp[i-1][j])==0) continue;
                int jj = j | (1<<cur);
                if (sz(dp[i][jj])==0) {
                    dp[i][jj] = s[n-i] + dp[i-1][j];
                }
                else {
                    dp[i][jj] = min(dp[i][jj], s[n-i] + dp[i-1][j]);
                }
            }
            for (int j=1; j<1<<10; j++) {
                int cnt = __builtin_popcount(j);
                if (sz(dp[i][j]) || cnt > i || 31 - __builtin_clz(j) <= cur) continue;
                int mn=1;
                int jj = j;
                for (; mn<10; mn++) {
                    if (jj & (1<<mn) && mn > cur) break;
                }
                string t(1, '0'+mn);
                if (mn != __builtin_ctz(j)) jj ^= 1<<mn;
                cnt = __builtin_popcount(jj);
                mn = __builtin_ctz(jj);
                for (int tt=i-cnt; tt; tt--) {
                    t.pb('0'+mn);
                }
                jj ^= 1<<mn;
                while (jj) {
                    mn = __builtin_ctz(jj);
                    t.pb('0'+mn);
                    jj ^= 1<<mn;
                }
                dp[i][j] = t;
            }
        }
        else {
            for (int j=1; j<=9; j++) {
                for (int msk=1; msk<1<<10; msk++) {
                    int cnt = __builtin_popcount(msk);
                    if (sz(dp[i][msk]) || cnt > i || !(msk & (1<<j)) || 31 - __builtin_clz(msk) < j) continue;
                    int jj = msk;
                    string t(1, '0'+j);
                    if (j != __builtin_ctz(jj)) jj ^= 1<<j;
                    cnt = __builtin_popcount(jj);
                    int mn = __builtin_ctz(jj);
                    for (int tt=i-cnt; tt; tt--) {
                        t.pb('0'+mn);
                    }
                    jj ^= 1<<mn;
                    while (jj) {
                        mn = __builtin_ctz(jj);
                        t.pb('0'+mn);
                        jj ^= 1<<mn;
                    }
                    dp[i][msk] = t;
                }
            }
        }
    }
    for (int i=n;; i++) {
        string res;
        for (int msk=1; msk<1<<10; msk++) {
            if (__builtin_popcount(msk) == k && sz(dp[i][msk])) {
                if (sz(res)==0) res=dp[i][msk];
                else res=min(res, dp[i][msk]);
            }
        }
        if (sz(res)) {
            cout<<res<<'\n';
            return 0;
        }
    }
    assert(0);
    return 0;
}