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



signed main() {
    ios_base::sync_with_stdio(0); cin.tie(0);
    int n,m; cin>>n>>m;
    char A[55][55];
    for (int i=1; i<=n; i++) cin>>(A[i]+1);
    int res = 1;
    for (int k=1; k<min(n,m); k++) {
        for (int i=1; i+k<=n; i++) {
            for (int j=1; j+k<=m; j++) {
                int cnt = 0;
                cnt += (A[i][j] == A[i+k][j]) + (A[i][j] == A[i][j+k]) + (A[i][j] == A[i+k][j+k]);
                if (cnt==3) res = (k+1)*(k+1);
            }
        }
    }
    cout<<res<<'\n';
    return 0;
}