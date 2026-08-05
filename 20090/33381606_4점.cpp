#include "aliens.h"

#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;


using Z = pair<pi, int>;

int square(int x) {
    return x * x;
}

using ld = long double;
#define double ld

double cross(pi l, pi r) {
    return (r.second - l.second) / double(l.first - r.first);
}

int getf(pi f, int x) {
    return f.first * x + f.second;
}

long long take_photos(signed n, signed m, signed K, std::vector<signed> r, std::vector<signed> c) {
    vector<pi> t;
    for (int i = 0; i < n; i++) {
        int x = r[i], y = c[i];
        if (x > y) {
            swap(x, y);
        }
        t.push_back(pi(x - 1, y));
    }

    sort(all(t), [](pi l, pi r) {
        return pi(l.first, -l.second) < pi(r.first, -r.second);
    });

    vector<pi> v(1, pi(minf, minf));

    for (auto i : t) {
        if (v.back().second < i.second) {
            v.push_back(i);
        }
    }

    K = min(K, signed(sz(v) - 1));

    int res = minf;

    for (int le = 0, ri = 2e12; le <= ri;) {
        int mid = (le + ri) / 2;

        vector<pi> dp(sz(v));

        deque<Z> hull(1, Z(pi(-2 * v[1].first, square(v[1].first)), 0));

        for (int i = 1; i < sz(v); i++) {
            auto [x, y] = v[i];

            while (sz(hull) >= 2) {
                if (getf(hull[0].first, y) > getf(hull[1].first, y)) {
                    hull.pop_front();
                }
                else {
                    break;
                }
            }

            dp[i].first = getf(hull[0].first, y) + square(y) + mid;
            dp[i].second = hull[0].second + 1;

            if (i < sz(v) - 1) {
                hull.push_back(Z(pi(-2 * v[i + 1].first, dp[i].first + square(v[i + 1].first) - square(max(0LL, y - v[i + 1].first))), dp[i].second));

                while (sz(hull) >= 3) {
                    pi p = hull[sz(hull) - 3].first, q = hull[sz(hull) - 2].first, r = hull[sz(hull) - 1].first;

                    if (cross(p, q) > cross(q, r)) {
                        swap(hull[sz(hull) - 2], hull[sz(hull) - 1]);
                        hull.pop_back();
                    }
                    else {
                        break;
                    }
                }
            }
        }

        if (dp.back().second >= K) {
            le = mid + 1;
            res = max(res, dp.back().first - mid * K);
        }
        else {
            ri = mid - 1;
        }
    }

    return res;
}

