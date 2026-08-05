#include<bits/stdc++.h>
#define int long long
#define zmrl(x) (int)((x).size())
#define ahen(x) (x).begin(), (x).end()
#define pb push_back
#define fi first
#define se second
using namespace std;
using pii = pair<int, int>;

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n,k,q; cin>>n>>k>>q;
    while (q--) {
        int a,b; cin>>a>>b;
        if (k==1) {
            cout << abs(a-b) << '\n';
            continue;
        }
        a--; b--;
        vector<int> A,B;
        while (a>0) {
            A.pb((a-1)%k);
            a = (a-1)/k;
        }
        A.pb(0);
        while (b>0) {
            B.pb((b-1)%k);
            b = (b-1)/k;
        }
        B.pb(0);
        reverse(ahen(A)); reverse(ahen(B));
        int lca_lev;
        for (int i=0; i<min(zmrl(A), zmrl(B)); i++) {
            if (A[i]!=B[i]) continue;
            lca_lev = i;
        }
        cout << zmrl(A)+zmrl(B)-2-lca_lev*2 << '\n';
    }
    return 0;
}