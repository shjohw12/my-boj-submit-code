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

int n,m;
int A[1010][26];
int B[1010][26];
int dp[1010][1010];

int go(int x, int y) {
    if (y == -1) return 0;
    if (y == m) return 1;
    if (~dp[x][y]) return dp[x][y];
    int &ret = dp[x][y];
    ret = inf;
    for (int i=0; i<26; i++) {
        if (A[x][i] == -1) continue;
        ret = min(ret, 1 + go(A[x][i], B[y][i]));
    }
    return ret;
}

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    string s,t; cin>>s>>t;
    n = sz(s), m = sz(t);

    memset(A[n], -1, sizeof A[n]);
    memset(B[m], -1, sizeof B[m]);
    memset(dp, -1, sizeof dp);

    for (int i=n-1; ~i; i--) {
        for (int j=0; j<26; j++) {
            A[i][j] = A[i+1][j];
        }
        A[i][s[i]-'a'] = i + 1;
    }


    for (int i=m-1; ~i; i--) {
        for (int j=0; j<26; j++) {
            B[i][j] = B[i+1][j];
        }
        B[i][t[i]-'a'] = i + 1;
    }

    cout<<go(0,0)<<'\n';

    return 0;
}