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
    vector<int> inv(100100);

    multiset<int> se;

    for (int i=1; i<=n; i++) {
        int a; cin>>a; ++inv[a];
        se.insert(a);
    }

    int res = 0, sum = 0;

    for (int i=1; sum < n; i++) {
        if (!inv[i]) {
            auto it = se.lower_bound(i);
            res += *it - i;
            --inv[*it];
            se.erase(it);
            ++sum;
        }
        else {
            sum += inv[i];
        }
    }

    cout<<res<<'\n';

    return 0;
}