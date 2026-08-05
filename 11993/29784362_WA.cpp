#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

inline int f(int x) {
    return x*x;
}

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n; cin>>n;
    multiset<int> left;
    set<int> need;
    int res = 0;
    for (int i=1; i<=n; i++) {
        assert(!(sz(left) && sz(need)));
        int a; cin>>a;
        while (sz(need) && a) {
            res += f(i - *need.begin());
            need.erase(need.begin());
            --a;
        }

        if (sz(left)) {
            res += f(i - *left.begin());
            left.erase(left.begin());
            while (a) {
                left.insert(i);
                --a;
            }
        }
        else {
            if (a == 0) need.insert(i);
            else {
                --a;
                while (a) {
                    left.insert(i);
                    --a;
                }
            }
        }
    }

    cout<<res<<'\n';

    return 0;
}