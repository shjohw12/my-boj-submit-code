#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

int A[405][405];
int psum[405][405];

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n,K; cin>>n>>K;
    for (int i=1; i<=n; i++) {
        for (int j=1; j<=n; j++) cin>>A[i][j];
    }
    for (int i=1; i<=n; i++) {
        for (int j=1; j<=n; j++) {
            psum[i][j] = psum[i][j-1] + A[i][j];
        }
    }

    auto getsum = [&](int x, int y) {
        if (y > n) y = n;
        if (y < 0) y = 0;
        return psum[x][y];
    };

    int res = 0;

    for (int i=1; i<=n; i++) {
        for (int j=1; j<=n; j++) {
            int cur = 0;
            for (int ii=i-K, jj=0; ii<=i; ii++, jj++) {
                if (ii <= 0) continue;
                cur += getsum(ii, j + jj) - getsum(ii, j - jj - 1);
            }
            for (int ii=i+1, jj=K-1; ii<=i+K && ii<=n; ii++, jj--) {
                cur += getsum(ii, j + jj) - getsum(ii, j - jj - 1);
            }
            res = max(res, cur);
        }
    }

    cout<<res<<'\n';


    return 0;
}