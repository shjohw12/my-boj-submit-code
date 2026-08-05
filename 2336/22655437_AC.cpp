#include <bits/stdc++.h>
#define int long long
#define zmrl(x) (int)((x).size())
#define ahen(x) (x).begin(), (x).end()
#define pb push_back
#define fi first
#define se second
using namespace std;
using pii = pair<int, int>;

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n, getidx[500500], getidx2[500500]; cin>>n;
    for (int i=1; i<=n; i++) {
        int a; cin>>a;
        getidx[a] = i;
    }
    for (int i=1; i<=n; i++) {
        int a; cin>>a;
        getidx2[a] = i;
    }
    int res = 0, a; cin>>a;
    set<pii> s;
    s.insert({getidx[a], getidx2[a]});
    for (int i=2; i<=n; i++) {
        cin>>a;
        int idx = getidx[a], idx2 = getidx2[a];
        auto it = s.lower_bound({idx, 0});
        if (it != s.begin()) {
            it--;
            if (it->se < idx2) {
                res++;
                continue;
            }
            it++;
        }
        while (it != s.end()) {
            if (idx2 < it->se) it = s.erase(it);
            else break;
        }
        s.insert({idx, idx2});
    }
    cout << n-res << '\n';
    return 0;
}