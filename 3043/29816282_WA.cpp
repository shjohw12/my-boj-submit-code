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
    vector<pi> X(n),Y(n);
    for (int i=0; i<n; i++) {
        cin>>X[i].first>>Y[i].first;
        --X[i].first, --Y[i].first;
        X[i].second = Y[i].second = i+1;
    }

    sort(all(X)); sort(all(Y));

    using P = pair<int,char>;

    vector<P> res;

    for (int tt=2; tt; tt--) {
        vector<pi> up,down;
        for (int i=0; i<n; i++) {
            if (X[i].first < i) down.push_back(pi(i - X[i].first, X[i].second));
            else if (X[i].first > i) up.push_back(pi(X[i].first - i, X[i].second));
        }
        reverse(all(down));

        for (auto [d, idx] : up) {
            while (d--) {
                res.push_back(P(idx, tt == 2 ? 'U' : 'L'));
            }
        }
        for (auto [d, idx] : down) {
            while (d--) {
                res.push_back(P(idx, tt == 1 ? 'D' : 'R'));
            }
        }
        X = Y;
    }

    cout<<sz(res)<<'\n';
    for (auto [i,j] : res) cout<<i<<' '<<j<<'\n';

    return 0;
}