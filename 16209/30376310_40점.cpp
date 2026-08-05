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

    int n; cin>>n;
    vector<int> u,v;
    for (int i=1; i<=n; i++) {
        int a; cin>>a;
        if (a < 0) u.push_back(a);
        else v.push_back(a);
    }

    sort(all(u)); sort(all(v), greater<int>());

    {
        vector<int> tmp;
        for (int i=sz(u)-1; i>=0; i-=2) {
            if (i&1) --i;
            tmp.push_back(u[i]);
        }
        for (int i=1; i<sz(u); i+=2) {
            tmp.push_back(u[i]);
        }

        swap(tmp,u);
    }

    {
        vector<int> tmp;
        for (int i=sz(v)-1; i>=0; i-=2) {
            if (i&1) --i;
            tmp.push_back(v[i]);
        }
        for (int i=1; i<sz(v); i+=2) {
            tmp.push_back(v[i]);
        }

        swap(tmp,v);
    }

    if (sz(v) == 0 || sz(u) == 0) {
        if (sz(u) == 0) swap(u,v);
        for (auto i : u) cout<<i<<' ';
        cout<<'\n';
        return 0;
    }

    if (v.front() < v.back()) reverse(all(v));

    if (u.back() > u.front()) reverse(all(u));

    v.insert(v.end(), all(u));

    for (auto i : v) cout<<i<<' ';
    cout<<'\n';




    return 0;
}