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

signed dp[5050][5050];

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    char A[5050];
    cin>>(A+1);
    int n=strlen(A+1);
    for (int i=0; i<26; i++) {
        assert(n<5000 || count(A+1, A+n+1, 'a'+i) < n);
    }
    signed res=0;
    for (int i=1; i<n; i++) {
        for (int j=i+1; j<=n; j++) {
            if (A[i]==A[j]) {
                res=max(res,dp[i][j]=dp[i-1][j-1]+1);
            }
        }
    }
    cout<<res<<'\n';
    return 0;
}