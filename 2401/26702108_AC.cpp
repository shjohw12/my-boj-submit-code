#include<bits/stdc++.h>
// #define int long long
#define sz(x) (int)(x).size()
#define all(x) (x).begin(),(x).end()
#define pb push_back
#define mp make_pair
#define mt make_tuple
#define x first
#define y second
using namespace std;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

char A[100100];
char S[505][10010];
int len[505];
int fail[505][10010];
int dp[100100];
int sfmax[100100];
vector<bool> match[505];

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);
    cin.getline(A+1, 100100);
    int L = strlen(A+1);
    int n; cin>>n; cin.get();
    for (int i=1; i<=n; i++) {
        match[i].resize(100100, 0);
        cin.getline(S[i]+1, 10010);
        len[i] = strlen(S[i]+1);
        for (int j=2,k=1; j<=len[i]; j++) {
            while (k>1 && S[i][j] != S[i][k]) k = fail[i][k-1] + 1;
            if (S[i][j] == S[i][k]) fail[i][j] = k++;
        }
    }
    for (int i=1; i<=n; i++) {
        int l = len[i];
        for (int j=1,k=1; j<=L; j++) {
            while (k>1 && A[j] != S[i][k]) k = fail[i][k-1] + 1;
            if (A[j] == S[i][k]) {
                if (k==l) {
                    match[i][j-l+1] = true;
                    k = fail[i][k] + 1;
                }
                else ++k;
            }
        }
    }
    int res = 0;
    for (int i=L; i; i--) {
        for (int j=1; j<=n; j++) {
            int l = len[j];
            if (match[j][i]) {
                dp[i] = max(dp[i], sfmax[i+l] + l);
                res = max(res, dp[i]);
            }
        }
        sfmax[i] = max(dp[i], sfmax[i+1]);
    }
    cout<<res<<'\n';
    return 0;
}