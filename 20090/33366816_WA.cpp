#include "aliens.h"

#include<bits/stdc++.h>
// #define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<long long, long long>;
const ll inf = 0x3f3f3f3f3f3f3f3f;
const ll minf = 0xc0c0c0c0c0c0c0c0;


using ld = long double;
#define double ld

double cross(pi l, pi r) {
    return (r.second - l.second) / double(l.first - r.first);
}

long long f(pi l, long long x) {
    return l.first * x + l.second;
}

using P = pair<pi, long long>;

long long take_photos(signed n, signed m, signed k, std::vector<signed> r, std::vector<signed> c) {
    vector<pi> t;

    for (long long i = 0; i < n; i++) {
        if (r[i] > c[i]) {
            swap(r[i], c[i]);
        }
        t.push_back(pi(r[i], c[i]));
    }

    sort(all(t));

    long long x = t[0].first, y = t[0].second;

    vector<pi> v(1, pi(-1, -1));

    for (long long i = 1; i < n; i++) {
        if (x == t[i].first) {
            y = t[i].second;
        }
        else {
            if (y < t[i].second) {
                v.push_back(pi(x, y));
                tie(x, y) = t[i];
            }
        }
    }

    v.push_back(pi(x, y));

    k = min(k, signed(sz(v)) - 1);

    long long res = minf;

    for (long long le = 0, ri = 1e12; le <= ri;) {
        long long mid = (le + ri) / 2;

        vector<pi> dp(sz(v));
        deque<P> hull;
        hull.push_back(P(pi(-2 * v[1].first, v[1].first * v[1].first - 2 * v[1].first), 0));


        for (long long i = 1; i < sz(v); i++) {
            long long y = v[i].second;

            while (sz(hull) >= 2) {
                if (f(hull[0].first, y) > f(hull[1].first, y)) {
                    hull.pop_front();
                }
                else {
                    break;
                }
            }

            dp[i].first = f(hull[0].first, y) + (y + 1) * (y + 1) + mid;
            dp[i].second = hull[0].second + 1;

            if (i < sz(v) - 1) {
                hull.push_back(P(pi(-2 * v[i + 1].first, dp[i].first + v[i + 1].first * v[i + 1].first - 2 * v[i + 1].first), dp[i].second));

                while (sz(hull) >= 3) {
                    pi p = hull[sz(hull) - 3].first, q = hull[sz(hull) - 2].first, r = hull.back().first;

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

        if (dp.back().second >= k) {
            le = mid + 1;
            res = max(res, -mid * k + dp.back().first);
        }
        else {
            ri = mid - 1;
        }
    }


    return res;
}
