#include<bits/stdc++.h>
// #define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;


const int N = 3e6;

int dp1[N+5];
ll dp2[N+5], dp3[N+5];


signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n; cin>>n;
    for (int i=1; i<=n; i++) {
        int a; cin>>a;
        for (int j=1; j*j<=a; j++) {
            if (a%j == 0) {
                dp1[j]++;
                if (j*j != a) dp1[a/j]++;
            }
        }
    }

    for (int i=1; i<=N; i++) {
        dp2[i] = ll(dp1[i]-1)*dp1[i] / 2;
    }

    for (int i=N; i>=1; i--) {
        dp3[i] = dp2[i];
        for (int j=i+i; j<=N; j+=i) {
            dp3[i] -= dp3[j];
        }
    }

    cout<<dp3[1]<<'\n';

    return 0;
}