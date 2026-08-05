#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

int A[300300][3];

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    set<int> se;

    int n; cin>>n;

    for (int i=1; i<=n; i++) {
        for (int j=0; j<3; j++) cin>>A[i][j];
    }

    se.insert(A[1][0]);
    se.insert(A[1][1]);
    se.insert(A[1][2]);

    int res = 1;

    for (int i=2; i<=n; i++) {
        bool chk = 1;
        for (int j=0; j<3; j++) {
            if (se.count(A[i][j])) {
                chk = 0;
                break;
            }
        }

        res += chk;

        for (int j=0; j<3; j++) {
            se.insert(A[i][j]);
        }
    }

    cout<<res<<'\n';

    return 0;
}