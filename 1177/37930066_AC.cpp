#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

#ifdef LOCAL
ostream &operator<<(ostream &os, pair<auto, auto> p) {
    os << '(' << p.first << ' ' << p.second << ')';
    return os;
}
template<typename C, typename T = typename enable_if<!is_same<C, string>::value, typename C::value_type>::type>
ostream &operator<<(ostream &os, C container) {
    os << '[';
    bool flag = false;
    for (auto x : container) {
        if (flag) {
            os << ' ';
        }
        flag = true;
        os << x;
    }
    os << ']';
    return os;
}
void debug_out() { cerr << endl; }
template<typename Head, typename... Tail>
void debug_out(Head H, Tail... T) {
    cerr << H;
    if (sizeof...(T)) {
        cerr << ", ";
    }
    debug_out(T...);
}
#define debug(...) cerr << #__VA_ARGS__ << " = ", debug_out(__VA_ARGS__)
#else
#define debug(...) 0xF
#endif

















signed main() {
#ifdef LOCAL
    freopen("debug.txt", "w", stderr);
    freopen("output.txt", "w", stdout);
#endif
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout << fixed << setprecision(20);




    int n, R, bx, by, bvx, bvy; cin >> n >> R >> bx >> by >> bvx >> bvy;

    vector<double> zip;
    vector<pair<double, double>> v;

    int cnt = 0;

    for (int i = 0; i < n; i++) {
        int x, y, vx, vy; cin >> x >> y >> vx >> vy;
        x -= bx, y -= by, vx -= bvx, vy -= bvy;
        // (x + vx * t, y + vy * t)

        int A = vx * vx + vy * vy;
        int B = 2 * (x * vx + y * vy);
        int C = x * x + y * y - R * R;

        if (A == 0) {
            assert(B == 0);
            if (C <= 0) {
                ++cnt;
            }
        }

        if (B * B - 4 * A * C < 0) {
            continue;
        }

        double L = (-B - sqrt(B * B - 4 * A * C)) / double(2 * A);
        double R = (-B + sqrt(B * B - 4 * A * C)) / double(2 * A);

        if (R >= 0) {
            if (L >= 0) {
                zip.push_back(L);
                zip.push_back(R);
                v.emplace_back(L, R);
            }
            else {
                zip.push_back(0);
                zip.push_back(R);
                v.emplace_back(0, R);
            }
        }
    }

    if (sz(zip) == 0) {
        cout << cnt << '\n';
        return 0;
    }


    sort(all(zip));
    zip.erase(unique(all(zip)), zip.end());



    vector<int> imos(sz(zip));

    for (auto [l, r] : v) {
        int lidx = lower_bound(all(zip), l) - zip.begin();
        int ridx = lower_bound(all(zip), r) - zip.begin();
        ++imos[lidx];
        if (ridx + 1 != sz(zip)) {
            --imos[ridx + 1];
        }
    }

    for (int i = 1; i < sz(imos); i++) {
        imos[i] += imos[i - 1];
    }

    cout << cnt + *max_element(all(imos)) << '\n';























    return 0;
}