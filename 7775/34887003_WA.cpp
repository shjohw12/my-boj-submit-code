#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;





signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n, p, k, d; cin >> n >> p >> k >> d;
    int x = d * (d - 1) / 2;



    if (x > p) {
        cout << "Wrong information" << '\n';
        return 0;
    }

    if (d == 1) {
        vector<int> v;
        if (n != k) {
            v.resize(n - 1, p / (n - 1));
            v.push_back(p % (n - 1));
        }
        else {
            if (p % n == 0) {
                v.resize(n, p / n);
            }
            else {
                cout << "Wrong information" << '\n';
            }
        }

        for (auto i : v) cout << i << '\n';
        return 0;
    }

    vector<int> v(d);
    iota(all(v), 0);
    reverse(all(v));

    v[0] += p - x;

    v.resize(n, 0);

    for (auto i : v) cout << i << '\n';

    return 0;
}