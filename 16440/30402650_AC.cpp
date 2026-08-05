#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;





signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n; string s; cin>>n>>s;

    for (int le=0,ri=-1,x=0;;) {
        while (ri-le+1 < n/2) {
            ++ri;
            if (s[ri] == 'k') ++x;
            else --x;
        }
        if (x == 0) {
            if (le == 0) {
                cout<<1<<'\n'<<ri+1<<'\n';
            }
            else {
                cout<<2<<'\n'<<le<<' '<<ri+1<<'\n';
            }
            return 0;
        }

        if (s[le] == 'k') --x;
        else ++x;
        ++le;
    }

    assert(0);

    return 0;
}