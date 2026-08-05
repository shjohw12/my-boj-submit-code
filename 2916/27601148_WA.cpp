#include<bits/stdc++.h>
#define int long long
#define sz(x) (int)(x).size()
#define all(x) (x).begin(),(x).end()
#define pb push_back
#define x first
#define y second
using namespace std;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;



signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n,k; cin>>n>>k;
    vector<int> v(n);
    for (auto &i : v) cin>>i;
    vector<bool> chk(360, 0);
    for (int msk=0; msk<1<<n; msk++) {
        int val = 0;
        for (int i=0; i<n; i++) {
            if (msk & (1<<i)) {
                val += v[i];
            }
            else {
                val -= v[i];
            }
        }
        chk[(val%360+360)%360] = 1;
    }
    while (k--) {
        int a; cin>>a;
        cout<<(chk[a] ? "YES" : "NO")<<'\n';
    }
    return 0;
}