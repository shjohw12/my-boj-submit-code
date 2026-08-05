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

    string a,b; cin>>a>>b;

    if (sz(a) != sz(b)) {
        cout<<0<<'\n';
        return 0;
    }

    int res = 0;

    int n = sz(a);

    for (int i=0; i<n; i++) {
        if (a[i] != b[i]) break;
        if (a[i] == '8') ++res;
    }

    cout<<res<<'\n';

    return 0;
}