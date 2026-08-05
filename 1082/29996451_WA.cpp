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
    if (n == 1) {
        cout<<0<<'\n';
        return 0;
    }
    vector<int> v(n);
    for (auto &i : v) cin>>i;

    int x; cin>>x;

    string res;

    while (1) {
        if (x < v[0]) break;
        int k = x / v[0];

        int r = 0;

        for (int i=1; i<n; i++) {
            if (x - (k-1) * v[0] >= v[i]) {
                r = i;
            }
        }

        res.push_back('0' + r);

        x -= v[r];
    }

    if (count(all(res), '0') == sz(res)) {

        while (sz(res)) {
            res.pop_back();
            x += v[0];
            if (x >= v[1]) {
                int r = 0;
                for (int i=1; i<n; i++) {
                    if (x >= v[i]) {
                        r = i;
                    }
                }
                res.push_back('0' + r);
                break;
            }
        }

        if (sz(res) == 0) res.push_back('0');

        reverse(all(res));
    }

    cout<<res<<'\n';

    return 0;
}