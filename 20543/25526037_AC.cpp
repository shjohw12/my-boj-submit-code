#include<bits/stdc++.h>
#define int long long
#define zmrl(x) signed((x).size())
#define ahen(x) (x).begin(),(x).end()
#define pb push_back
#define mp make_pair
#define mt make_tuple
#define fi first
#define se second
using namespace std;
using pi = pair<int,int>;

const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

int n,m;
int A[2020][2020];
int res[2020][2020];
int psum[2020][2020];

int f(int x) {
    return max(0LL, x);
}

signed main() {
    ios_base::sync_with_stdio(0); cin.tie(0);
    cin>>n>>m;
    for (int i=1; i<=n; i++) {
        for (int j=1; j<=n; j++) cin>>A[i][j];
    }
    for (int i=1; i<=n-m/2*2; i++) {
        for (int j=1; j<=n-m/2*2; j++) {
            A[i][j] = -A[i][j];
            int p = A[i][j] - ( psum[i][j-1] + psum[i-1][j] - psum[i-1][j-1] - (psum[f(i-m)][j] + psum[i][f(j-m)] - psum[f(i-m)][f(j-m)]) );
            res[i+m/2][j+m/2] = p;
            psum[i][j] = psum[i][j-1] + psum[i-1][j] - psum[i-1][j-1] + p;
        }
    }
    // for (int i=1; i<=n; i++) {
        // for (int j=1; j<=n; j++) printf("%lld ", psum[i][j]);
        // printf("\n");
    // }
    for (int i=1; i<=n; i++) {
        for (int j=1; j<=n; j++) cout<<res[i][j]<<' ';
        cout<<'\n';
    }
    return 0;
}