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

    int n,m; cin>>n>>m;
    vector<pi> A(n), B(m);

    for (int i=0; i<n; i++) {
        cin>>A[i].first;
        A[i].second = i;
    }

    for (int i=0; i<m; i++) {
        cin>>B[i].first;
        B[i].second = i;
    }

    pi xmx = *max_element(all(A));
    pi ymx = *max_element(all(B));

    int x = 0, y = 0;

    int res = 0;

    while (A[x].first != xmx.first) {
        res += int(1e9)*A[x].first + B[y].first;
        ++x;
    }

    while (B[y].first != ymx.first) {
        res += int(1e9)*A[x].first + B[y].first;
        ++y;
    }

    while (x < xmx.second) {
        res += int(1e9)*A[x].first + B[y].first;
        ++x;
    }

    while (y < m-1) {
        res += int(1e9)*A[x].first + B[y].first;
        ++y;
    }

    while (x < n-1) {
        res += int(1e9)*A[x].first + B[y].first;
        ++x;
    }

    res += int(1e9)*A[x].first + B[y].first;

    cout<<res<<'\n';

    return 0;
}