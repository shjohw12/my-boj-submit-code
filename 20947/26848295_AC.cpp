#include<bits/stdc++.h>
#define int long long
#define sz(x) (int)(x).size()
#define all(x) (x).begin(),(x).end()
#define pb push_back
#define mp make_pair
#define mt make_tuple
#define x first
#define y second
using namespace std;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

int n;
char A[2020][2020];

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);
    cin>>n;
    vector<int> rinv[2020], cinv[2020];
    for (int i=1; i<=n; i++) cin>>(A[i]+1);

    for (int i=1; i<=n; i++) {
        for (int j=1; j<=n; j++) {
            if (A[i][j] == 'O' || A[i][j] == 'X') {
                rinv[i].pb(j);
                cinv[j].pb(i);
            }
        }
    }

    for (int i=1; i<=n; i++) {
        for (int j=1; j<=n; j++) {
            if (A[i][j] == '.') {
                bool yes = true;
                auto it = lower_bound(all(rinv[i]), j);
                if (it != rinv[i].end()) {
                    if (A[i][*it] == 'O') {
                        yes = false;
                    }
                }
                if (!yes) continue;
                if (it != rinv[i].begin()) {
                    --it;
                    if (A[i][*it] == 'O') {
                        yes = false;
                    }
                }
                if (!yes) continue;
                it = lower_bound(all(cinv[j]), i);
                if (it != cinv[j].end()) {
                    if (A[*it][j] == 'O') {
                        yes = false;
                    }
                }
                if (!yes) continue;
                if (it != cinv[j].begin()) {
                    --it;
                    if (A[*it][j] == 'O') {
                        yes = false;
                    }
                }
                if (yes) {
                    A[i][j] = 'B';
                }
            }
        }
    }
    for (int i=1; i<=n; i++) cout<<(A[i]+1)<<'\n';
    return 0;
}