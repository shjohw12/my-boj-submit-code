#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;



double cross(pi l, pi r) {
    return (r.second - l.second) / double(l.first - r.first);
}

int get(pi f, int x) {
    return f.first * x + f.second;
}

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);



    int n; cin >> n;
    vector<int> a(n), b(n);
    for (auto &i : a) {
        cin >> i;
    }
    for (auto &i : b) {
        cin >> i;
    }

    deque<pi> hull(1, pi(b[0], 0));

    for (int i = 1; i < n; i++) {
        while (sz(hull) >= 2 && get(hull[0], a[i]) > get(hull[1], a[i])) {
            hull.pop_front();
        }

        hull.push_back(pi(b[i], get(hull[0], a[i])));

        if (i != n - 1) {
            while (sz(hull) >= 3) {
                pi p = hull[sz(hull) - 3], q = hull[sz(hull) - 2], r = hull[sz(hull) - 1];
                if (cross(p, q) > cross(q, r)) {
                    swap(hull[sz(hull) - 2], hull.back());
                    hull.pop_back();
                }
                else {
                    break;
                }
            }
        }
    }

    cout << hull.back().second << '\n';



    return 0;
}