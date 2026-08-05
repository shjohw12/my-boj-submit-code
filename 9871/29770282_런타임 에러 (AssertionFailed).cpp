#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

int P[100100];
int inv[100100];
int D[100100];
int dinv[100100];
int res[100100];

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n,m,q; cin>>n>>m>>q;
    for (int i=1; i<=m; i++) {
        cin>>P[i];
        inv[P[i]] = i;
    }

    vector<int> v;

    for (int i=0;;) {
        v.push_back(i);
        if (i == m) break;
        int nxt = inv[i+1];
        D[nxt] = D[i] + 1;
        dinv[D[nxt]] = nxt;
        // printf("D[%lld] : %lld\ndinv[%lld] : %lld\n\n", nxt, D[nxt], D[nxt], dinv[D[nxt]]);
        i = nxt;
    }

    for (int i=1; i<=n; i++) {
        if (i <= m) {
            assert(res[D[i]] == 0);
            res[D[i]] = i;
        }
        else {
            if (D[m] <= 2*m - i) {
                int d = i - m + D[m];
                assert(res[d] == 0);
                res[d] = i;
            }
            else {
                int d = D[m] - 2*m + i;
                d = m + dinv[d];
                assert(res[d] == 0);
                res[d] = i;
            }
        }
    }

    reverse(res+1, res+n+1);
    while (q--) {
        int a; cin>>a;
        cout<<res[a]<<'\n';
    }


    return 0;
}