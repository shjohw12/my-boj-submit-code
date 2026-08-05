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

    int n; cin>>n;
    for (int i=1; i<=n; i++) {
        for (int j=0; j<3; j++) cin>>A[i][j];
    }

    int res = n;

    vector<int> par(n+5, -1);

    function<int(int)> Find = [&](int x) {
        return par[x] == -1 ? x : par[x] = Find(par[x]);
    };

    for (int i=1; i<n; i++) {
        bool ok = 0;
        for (int j=0; j<3; j++) {
            for (int k=0; k<3; k++) {
                if (A[i][j] == A[i+1][k]) {
                    ok = 1;
                    if (ok) break;
                }
            }
            if (ok) break;
        }

        if (ok) {
            int a = Find(i), b = Find(i+1);
            if (a != b) {
                --res;
                par[a] = b;
            }
        }
    }

    cout<<res<<'\n';

    return 0;
}