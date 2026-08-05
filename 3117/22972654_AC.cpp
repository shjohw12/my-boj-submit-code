#include <bits/stdc++.h>
#define int long long
#define zmrl(x) (int)((x).size())
#define ahen(x) (x).begin(), (x).end()
#define pb push_back
#define fi first
#define se second
using namespace std;
using pii = pair<int, int>;

int st[100100][30];

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n,k,m; cin>>n>>k>>m;
    int A[100100];
    for (int i=1; i<=n; i++) cin>>A[i];
    for (int i=1; i<=k; i++) cin>>st[i][0];
    for (int j=1; j<30; j++) {
        for (int i=1; i<=k; i++) {
            st[i][j] = st[st[i][j-1]][j-1];
        }
    }
    for (int i=1; i<=n; i++) {
        int cur = A[i];
        for (int j=29; j>=0; j--) {
            if ((m-1) & (1LL<<j)) {
                cur = st[cur][j];
            }
        }
        cout << cur << ' ';
    }
    return 0;
}