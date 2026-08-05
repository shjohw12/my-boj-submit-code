#include<bits/stdc++.h>
#define int long long
#define zmrl(x) signed((x).size())
#define ahen(x) (x).begin(),(x).end()
#define pb push_back
#define mp make_pair
#define fi first
#define se second
using namespace std;
using pii = pair<int,int>;
const int minf = -1e18;

const int dx[][4] = { {0,0,0,0}, {0,1,2,3}, {0,0,1,1}, {0,1,1,2}, {0,0,0,1}, {0,1,2,2}, {0,1,1,1}, {0,0,1,2},
{0,0,0,1}, {0,1,1,2}, {0,1,1,1}, {0,1,1,2}, {0,0,1,1} };

const int dy[][4] = { {0,1,2,3}, {0,0,0,0}, {0,1,1,2}, {0,-1,0,-1}, {0,1,2,2}, {0,0,-1,0}, {0,0,1,2}, {0,1,0,0},
{0,1,2,1}, {0,-1,0,0}, {0,-1,0,1}, {0,0,1,0}, {0,1,0,1} };

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int A[105][105];
    for (int tc=1;; tc++) {
        int n; cin>>n;
        if (!n) break;
        for (int i=0; i<n+5; i++) {
            for (int j=0; j<n+5; j++) A[i][j] = minf;
        }
        cout<<tc<<". ";
        for (int i=1; i<=n; i++) {
            for (int j=1; j<=n; j++) cin>>A[i][j];
        }
        int res = minf;
        for (int i=1; i<=n; i++) {
            for (int j=1; j<=n; j++) {
                for (int k=0; k<13; k++) {
                    int tmp = 0;
                    for (int o=0; o<4; o++) {
                        tmp += A[i+dx[k][o]][j+dy[k][o]];
                    }
                    res = max(res, tmp);
                }
            }
        }
        cout<<res<<'\n';
    }
    return 0;
}