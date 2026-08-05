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
    vector<int> v(n);
    for (auto &i : v) cin>>i;
    if (accumulate(all(v), 0LL) % 3) {
        cout<<"NO"<<'\n';
        return 0;
    }

    int c1=0, c2=0;

    vector<int> u;

    for (auto i : v) {
        if (i % 3 == 1) {
            ++c1;
            u.push_back(i);
        }
        else if (i % 3 == 2) ++c2;
    }

    c1 -= c2;

    if (c1 <= 0) {
        cout<<"YES"<<'\n';
        return 0;
    }

    assert(c1 % 3 == 0);

    sort(all(u), greater<int>());

    cout<<(u[c1/3-1] >= 4 ? "YES" : "NO")<<'\n';

    return 0;
}