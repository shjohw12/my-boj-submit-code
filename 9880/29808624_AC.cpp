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
    multiset<pi> se;
    for (int i=1; i<=n; i++) {
        int a,b; cin>>a>>b;
        se.insert(pi(b, a));
    }

    auto it = se.begin();
    int last1 = it->first, last2 = 0;
    it = se.erase(it);

    int res = 1;

    while (it != se.end()) {
        if (last2 > last1) swap(last1, last2);
        if (it->second < last2) {
            ++it;
            continue;
        }
        if (it->second < last1) {
            last2 = it->first;
        }
        else {
            last1 = it->first;
        }
        it = se.erase(it);
        ++res;
    }

    cout<<res<<'\n';

    return 0;
}