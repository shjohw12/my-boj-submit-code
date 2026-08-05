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
    vector<int> r(n), c(n);

    for (auto &i : r) {
        cin>>i;
        if (i > n) {
            cout<<-1<<'\n';
            return 0;
        }
    }

    for (auto &i : c) {
        cin>>i;
        if (i > n) {
            cout<<-1<<'\n';
            return 0;
        }
    }

    if (accumulate(all(r), 0LL) != accumulate(all(c), 0LL)) {
        cout<<-1<<'\n';
        return 0;
    }

    priority_queue<pi> pq;

    for (int i=0; i<n; i++) {
        if (c[i] > 0) pq.push(pi(c[i], i));
    }

    vector<vector<int>> res(n, vector<int>(n));

    for (int i=0; i<n; i++) {
        vector<pi> t;
        while (r[i] && sz(pq)) {
            auto [mx,idx] = pq.top(); pq.pop();
            res[i][idx] = 1;
            --r[i], --mx;
            if (mx > 0) t.push_back(pi(mx, idx));
        }

        if (r[i]) {
            cout<<-1<<'\n';
            return 0;
        }

        for (auto &it : t) pq.push(it);
    }

    if (sz(pq)) {
        cout<<-1<<'\n';
        return 0;
    }

    cout<<1<<'\n';

    for (int i=0; i<n; i++) {
        for (int j=0; j<n; j++) {
            cout<<res[i][j];
        }
        cout<<'\n';
    }

    return 0;
}