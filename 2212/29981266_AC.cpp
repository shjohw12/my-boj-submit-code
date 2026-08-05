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
    vector<int> v(n);
    for (auto &i : v) cin>>i;

    sort(all(v));

    vector<pi> u;

    for (int i=0; i<n-1; i++) {
        u.push_back(pi(v[i+1] - v[i], i));
    }

    sort(all(u), greater<pi>());

    vector<int> ers;

    for (int i=0; i<min(k-1, sz(u)); i++) {
        ers.push_back(u[i].second);
    }

    sort(all(ers), greater<int>());

    int sum = -1;

    int res = 0;

    for (int i=0; i<n; i++) {
        if (sum == -1) sum = 0;
        else {
            sum += v[i] - v[i-1];
        }

        if (sz(ers) && ers.back() == i) {
            res += sum;
            sum = -1;
            ers.pop_back();
        }
    }

    res += sum;

    cout<<res<<'\n';

    return 0;
}