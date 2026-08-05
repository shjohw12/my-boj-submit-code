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

    vector<pi> v;

    for (int i=0; i<n; i++) {
        int a; cin>>a;

        while (sz(v) && v.back().first >= a) {
            v.pop_back();
        }

        v.push_back(pi(a, i));
    }

    int x; cin>>x;

    string res;

    while (1) {
        if (x < v[0].first) break;

        int k = x / v[0].first;

        int r = v[0].second;

        int y = v[0].first;

        for (int i=1; i<sz(v); i++) {
            if (x - (k-1) * v[0].first >= v[i].first) {
                r = v[i].second;
                y = v[i].first;
            }
        }

        res.push_back('0' + r);

        x -= y;
    }

    if (count(all(res), '0') == sz(res)) {

        if (sz(v) == 1) {
            cout<<0<<'\n';
            return 0;
        }


        while (sz(res)) {
            res.pop_back();
            x += v[0].first;
            if (x >= v[1].first) {
                int r = 0;
                for (int i=1; i<n; i++) {
                    if (x >= v[i].first) {
                        r = v[i].second;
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