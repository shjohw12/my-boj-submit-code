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
        int res = 0;
        while (a != b) {
            if (a > b) {
                a = (a-1)/k;
            }
            else {
                b = (b-1)/k;
            }
            res++;
        }
        cout << res << '\n';
    }
    return 0;
}