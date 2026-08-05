#include<bits/stdc++.h>
#define int long long
#define double long double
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

int n,K;
double A[2525];
double mul[2525][2525];
double dp1[2525][2525];
double dp2[2525][15];

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);
    cout<<fixed<<setprecision(10);
    cin>>n>>K;
    for (int i=1; i<=n; i++) {
        cin>>A[i];
        A[i] = 1-A[i];
        dp1[i][i] = A[i];
        mul[i][i] = A[i];
    }
    for (int i=1; i<n; i++) {
        for (int j=i+1; j<=n; j++) {
            mul[i][j] = mul[i][j-1] * (j-i+1) * A[j] / (j-i);
        }
    }

    for (int i=1; i<n; i++) {
        for (int j=i+1; j<=n; j++) {
            dp1[i][j] = dp1[i][j-1] - mul[i][j-1] * A[j] + mul[i][j];
        }
    }

    for (int i=1; i<=n; i++) {
        dp2[i][1] = dp1[i][n];
    }


    for (int k=2; k<=K; k++) {
        for (int i=1; i<=n; i++) {
            if (n-i+1 < k) continue;
            for (int j=i; j<=n; j++) {
                if (n-j < k-1) continue;
                dp2[i][k] = max(dp2[i][k], dp1[i][j] + dp2[j+1][k-1]);
            }
        }
    }


    double res = dp2[1][1];
    for (int i=2; i<=K; i++) res = max(res, dp2[1][i]);
    cout<<res<<'\n';

    return 0;
}