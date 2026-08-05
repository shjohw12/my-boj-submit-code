#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

char A[10010][505];
bool B[10010][505];

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n,m; cin>>n>>m;
    for (int i=1; i<=n; i++) cin>>(A[i]+1);

    for (int i=1; i<=n; i++) B[i][1] = 1;

    for (int j=1; j<m; j++) {
        for (int i=1; i<=n; i++) {
            if (B[i][j]) {
                if (A[i-1][j+1] == '.' && B[i-1][j+1] == 0) {
                    B[i-1][j+1] = 1;
                }
                else if (A[i][j+1] == '.' && B[i][j+1] == 0) {
                    B[i][j+1] = 1;
                }
                else if (A[i+1][j+1] == '.' && B[i+1][j+1] == 0) {
                    B[i+1][j+1] = 1;
                }
            }
        }
    }

    int res = 0;
    for (int i=1; i<=n; i++) {
        res += B[i][m];
    }
    cout<<res<<'\n';

    return 0;
}