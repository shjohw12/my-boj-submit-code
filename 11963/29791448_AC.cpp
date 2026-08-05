#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

int A[50050];

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n; cin>>n;
    set<int> s;
    for (int i=1; i<=2*n; i++) s.insert(i);
    for (int i=1; i<=n; i++) {
        cin>>A[i];
        s.erase(A[i]);
    }

    set<int> t;

    while (sz(s) != sz(t)) {
        t.insert(*s.begin());
        s.erase(s.begin());
    }

    int res = 0;

    for (int i=1; i<=n/2; i++) {
        auto it = s.lower_bound(A[i]);
        if (it != s.end()) {
            ++res;
            s.erase(it);
        }
    }
    for (int i=n/2+1; i<=n; i++) {
        auto it = t.lower_bound(A[i]);
        if (it != t.begin()) {
            ++res;
            t.erase(prev(it));
        }
    }

    cout<<res<<'\n';

    return 0;
}