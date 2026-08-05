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

int Cnt[N+5];
ll dp1[N+5], dp2[N+5], dp3[N+5];

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n; cin>>n;
    for (int i=1; i<=n; i++) {
        int a; cin>>a; ++Cnt[a];
    }

    for (int i=1; i<=N; i++) {
        for (int j=i; j<=N; j+=i) {
            dp1[i] += Cnt[j];
        }
    }

    for (int i=1; i<=N; i++) {
        dp2[i] = ll(dp1[i] - 1) * dp1[i] / 2;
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