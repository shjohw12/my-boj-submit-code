#include<bits/stdc++.h>
#define int long long
#define double long double
#define sz(x) (int)(x).size()
#define all(x) (x).begin(),(x).end()
#define pb push_back
#define x first
#define y second
using namespace std;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

char A[55][55];
char B[55][55];


signed main() {
    ios::sync_with_stdio(0); cin.tie(0);
    int n,m; cin>>n>>m;
    for (int i=1; i<=n; i++) cin>>(A[i]+1);
    for (int i=1; i<=n; i++) cin>>(B[i]+1);
    int cnt = 0;
    for (int i=1; i<=n-2; i++) {
        for (int j=1; j<=m-2; j++) {
            if (A[i][j] != B[i][j]) {
                ++cnt;
                for (int ii=i; ii<=i+2; ii++) {
                    for (int jj=j; jj<=j+2; jj++) {
                        A[ii][jj]^=1;
                    }
                }
            }
        }
    }
    for (int i=1; i<=n; i++) {
        for (int j=1; j<=n; j++) {
            if (A[i][j] != B[i][j]) {
                cout<<-1<<'\n';
                return 0;
            }
        }
    }
    cout<<cnt<<'\n';
    return 0;
}