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

    int n; cin >> n;
    vector<pi> a(n);
    for (auto &[i, j] : a) {
        cin >> i >> j;
    }

    using ti = tuple<int, int, int>;
    vector<ti> verti, hori;

    for (int i = 0; i < n; i++) {
        int  j = (i + 1) % n;
        // 수직선
        if (a[i].first == a[j].first) {
            verti.emplace_back(a[i].first, min(a[i].second, a[j].second), max(a[i].second, a[j].second));
        }
        // 수평선
        else if (a[i].second == a[j].second) {
            hori.emplace_back(a[i].second, min(a[i].first, a[j].first), max(a[i].first, a[j].first));
        }
    }

    vector<pi> xorder, yorder;

    for (int i = 0; i < sz(verti); i++) {
        auto [x, bot, top] = verti[i];
        for (int j = 0; j < sz(hori); j++) {
            auto [y, left, right] = hori[j];
            if (left <= x && x <= right && bot <= y && y <= top) {
                if (x == 8 && y == 3) {
                    cout << x << ' ' << bot << ' ' << top << endl;
                    cout << y << ' ' << left << ' ' << right << endl;
                }
                xorder.emplace_back(x, y);
                yorder.emplace_back(y, x);
            }
        }
    }

    sort(all(xorder));
    xorder.erase(unique(all(xorder)), xorder.end());
    sort(all(yorder));
    yorder.erase(unique(all(yorder)), yorder.end());


    int res = 0;

    for (int i = 0; i < sz(xorder); i++) {
        // 이 점이 좌하단 점
        auto [x1, y1] = xorder[i];

        // cout << "x:" << x1 << ' ' << "y:" << y1 << endl;

        auto it = upper_bound(all(xorder), pi(x1, y1));

        int x2, y2;

        if (it != xorder.end() && it->first == x1) {
            tie(x2, y2) = *it;
        }
        else {
            continue;
        }

        it = upper_bound(all(yorder), pi(y1, x1));

        int x3, y3;

        if (it != yorder.end() && it->first == y1) {
            tie(y3, x3) = *it;
        }
        else {
            continue;
        }


        it = upper_bound(all(xorder), pi(x3, y3));

        int x4, y4;

        if (it != xorder.end() && it->first == x3 && it->second == y2) {
            tie(x4, y4) = *it;
        }
        else {
            continue;
        }

        it = upper_bound(all(yorder), pi(y2, x2));

        if (it != yorder.end() && it->first == y4 && it->second == x4) {

        }
        else {
            continue;
        }

        array<bool, 4> chk = { false, false, false, false };

        for (int j = 0; j < sz(verti); j++) {
            auto [x, bot, top] = verti[j];

            if (x == x1 && bot <= y1 && y2 <= top) {
                chk[0] = true;
            }
            if (x == x3 && bot <= y1 && y2 <= top) {
                chk[1] = true;
            }
        }
        for (int j = 0; j < sz(hori); j++) {
            auto [y, left, right] = hori[j];

            if (y == y1 && left <= x1 && x3 <= right) {
                chk[2] = true;
            }
            if (y == y2 && left <= x1 && x3 <= right) {
                chk[3] = true;
            }
        }

        if (chk[0] && chk[1] && chk[2] && chk[3]) {
            // cout << x1 << ' ' << y1 << ' ' << x4 << ' ' << y4 << endl;
            ++res;
        }

    }


    cout << res << '\n';



    return 0;
}