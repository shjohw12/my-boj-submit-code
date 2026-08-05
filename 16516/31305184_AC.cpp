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

    using P = pair<int, double>;

    vector<P> A(n);
    for (auto &i : A) cin >> i.first >> i.second;

    sort(all(A));

    function<double(int, int)> solve = [&](int le, int ri) {
        if (le >= ri) return 0.;

        int l = (le + ri) / 2;
        int r = l + 1;

        double mx_ret = 0;
        double mx_r = r;

        while (r <= ri) {
            double cur = (A[r].second - A[l].second) / (A[r].first - A[l].first);

            if (cur > mx_ret) {
                mx_ret = cur;
                mx_r = r;
            }

            ++r;
        }

        while (le <= l) {
            double cur = (A[mx_r].second - A[l].second) / (A[mx_r].first - A[l].first);

            mx_ret = max(mx_ret, cur);

            --l;
        }

        l = (le + ri) / 2;
        r = l + 1;

        double mn_ret = 0;
        double mn_r = r;

        while (r <= ri) {
            double cur = (A[r].second - A[l].second) / (A[r].first - A[l].first);

            if (cur < mn_ret) {
                mn_ret = cur;
                mn_r = r;
            }

            ++r;
        }

        while (le <= l) {
            double cur = (A[mn_r].second - A[l].second) / (A[mn_r].first - A[l].first);

            mn_ret = min(mn_ret, cur);

            --l;
        }

        double ret = max(mx_ret, -mn_ret);

        ret = max(ret, solve(le, (le + ri) / 2));
        ret = max(ret, solve((le + ri) / 2 + 1, ri));

        return ret;
    };

    cout << fixed << setprecision(10);

    cout << solve(0, n - 1) << '\n';




    return 0;
}