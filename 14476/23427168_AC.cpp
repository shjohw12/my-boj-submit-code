#include<bits/stdc++.h>
#define int long long
#define zmrl(x) (int)((x).size())
#define ahen(x) (x).begin(), (x).end()
#define pb push_back
#define fi first
#define se second
using namespace std;
using pii = pair<int, int>;

int A[1000100];
int dp[1000100];
int rdp[1000100];

int gcd(int x, int y) {
    return y ? gcd(y, x%y) : x;
}

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n; cin>>n;

    for (int i=1; i<=n; i++) cin>>A[i];

    dp[1] = A[1]; rdp[n] = A[n];
    for (int i=2; i<=n; i++) {
        dp[i] = gcd(A[i], dp[i-1]);
    }
    for (int i=n-1; i>=1; i--) {
        rdp[i] = gcd(A[i], rdp[i+1]);
    }
    int resg=-1, resv;
    for (int i=1; i<=n; i++) {
        int g = i==1 ? rdp[i+1] : (i==n ? dp[i-1] : gcd(dp[i-1], rdp[i+1]));
        if (A[i]%g) {
            if (g > resg) {
                resg = g;
                resv = A[i];
            }
        }
    }
    cout << resg;
    if (resg>0) cout << ' ' << resv << '\n';
    return 0;
}