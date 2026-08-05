#include<bits/stdc++.h>
#define zmrl(x) (int)((x).size())
#define ahen(x) (x).begin(),(x).end()
#define pb push_back
#define mp make_pair
#define fi first
#define se second
using namespace std;
using pii = pair<int,int>;

int main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    char A[5050];
    int dp[5050];
    cin>>(A+1);
    int n=strlen(A+1);
    for (int j=1; j<n; j++) dp[j]=0;
    int res=0;
    for (int i=1; i<n; i++) {
        for (int j=n; j>=i+1; j--) {
            if (A[i]==A[j]) res=max(res, dp[j]=dp[j-1]+1);
            else dp[j]=0;
        }
    }
    cout<<res<<'\n';
    return 0;
}