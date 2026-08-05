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



signed main() {
    ios::sync_with_stdio(0); cin.tie(0);
    int n; cin>>n;
    multiset<int,greater<int> > se;
    for (int i=1; i<=n; i++) {
        int a; cin>>a;
        se.insert(a);
    }
    int res = 1;
    int prv = inf;
    while (sz(se)) {
        if (*se.begin() >= prv) {
            ++res;
        }
        prv = *se.begin();
        se.erase(se.begin());
    }
    cout<<res<<'\n';
    return 0;
}