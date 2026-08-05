#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

const int mod = int(1e9) + 9;
int fail[105][26][105];
int dp[105][105];
int pw[105] = {1};

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    for (int i=1; i<=100; i++) {
        pw[i] = pw[i-1]*26%mod;
    }

    int L; cin>>L;
    string s; cin>>s;

    int n = sz(s);

    string t;

    for (int k=0; k<n; k++) {
        for (int l=0; l<26; l++) {
            t.push_back('a' + l);
            for (int i=1,j=0; i<sz(t); i++) {
                while (j && t[i] != t[j]) j = fail[k][l][j-1];
                if (t[i] == t[j]) fail[k][l][i] = ++j;
            }
            t.pop_back();
        }
        t.push_back(s[k]);
    }

    dp[0][0] = 1;

    int res = 0;


    for (int i=1; i<=L; i++) {

        for (int j=0; j<n; j++) {

            for (int l=0; l<26; l++) {
                if (j == n-1 && (s.back() - 'a') == l) {
                    res += dp[i-1][j] * pw[L-i] % mod;
                    if (res >= mod) res -= mod;
                    continue;
                }

                if (s[j+1] - 'a' == l) {
                    dp[i][j+1] += dp[i-1][j];
                    if (dp[i][j+1] >= mod) dp[i][j+1] -= mod;
                }
                else {
                    int &ref = dp[i][fail[j][l][j]];
                    ref += dp[i-1][j];
                    if (ref >= mod) ref -= mod;
                }

            }


        }
    }


    cout<<res<<'\n';


    return 0;
}