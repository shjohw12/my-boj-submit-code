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

    int n,k; cin>>n>>k;
    string s; cin>>s;

    set<pi> se1;
    set<pi> se2;

    for (int i=0; i<n; i++) {
        se1.insert(pi(i, s[i] - '0'));
        se2.insert(pi(s[i] - '0', i));
    }

    auto it = se1.begin();


    vector<int> res;

    while (it != se1.end()) {

        int x = it->second;
        if (sz(se1) == k) {
            --k;
            it = se1.erase(it);
            continue;
        }

        auto jt = se2.lower_bound(pi(x, inf));

        if (jt != se2.end() && jt->second - it->first <= k) {
            --k;
        }
        else {
            res.push_back(x);
        }
        se2.erase(pi(it->second, it->first));
        it = se1.erase(it);
    }

    for (auto i : res) cout<<i;

    cout<<'\n';

    return 0;
}