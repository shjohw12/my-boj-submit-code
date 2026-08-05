#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;









// dp[x][i] : b를 x개 뽑아서 i를 만드는 것 중 사전 순 최소
map<int, int> dp[20];



signed main() {
#ifdef LOCAL
    freopen("debug.txt", "w", stderr);
    freopen("output.txt", "w", stdout);
#endif
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout << fixed << setprecision(20);




    int n; cin >> n;

    vector<int> a(n), b(n);

    for (int i = 0; i < n; i++) {
        cin >> a[i];
    }

    int alla = accumulate(all(a), 0LL);

    for (int i = 0; i < n; i++) {
        cin >> b[i];
        a[i] += b[i];
    }

    int middle = n / 2;

    int dif = inf;
    int res_bit = -1;

    for (int bit = 0; bit < 1 << middle; bit++) {
        int sum = 0;
        for (int i = 0; i < middle; i++) {
            if (bit & (1 << i)) {
                sum += a[middle - 1 - i];
            }
        }

        auto &ref = dp[__builtin_popcount(bit)];

        auto it = ref.find(sum);

        if (it == ref.end()) {
            ref[sum] = bit;
        }
    }


    for (int bit = 0; bit < 1 << middle; bit++) {
        int sum = 0;
        for (int i = 0; i < middle; i++) {
            if (bit & (1 << i)) {
                sum += a[n - 1 - i];
            }
        }

        auto &ref = dp[middle - __builtin_popcount(bit)];

        auto it = ref.lower_bound(alla - sum);

        auto jt = it;

        for (int tt = 5; tt && jt != ref.end(); tt--) {
            auto [left_sum, left_bit] = *jt;

            int curdif = abs(left_sum + sum - alla);

            if (curdif < dif) {
                dif = curdif;
                res_bit = left_bit << middle | bit;
            }
            else if (curdif == dif) {
                res_bit = min(res_bit, left_bit << middle | bit);
            }

            ++jt;
        }

        jt = it;

        if (jt != ref.begin()) {
            for (int tt = 5; tt; tt--) {
                --jt;
                auto [left_sum, left_bit] = *jt;

                int curdif = abs(left_sum + sum - alla);

                if (curdif < dif) {
                    dif = curdif;
                    res_bit = left_bit << middle | bit;
                }
                else if (curdif == dif) {
                    res_bit = min(res_bit, left_bit << middle | bit);
                }

                if (jt == ref.begin()) {
                    break;
                }
            }
        }

        it = ref.lower_bound(sum - alla);

        jt = it;

        for (int tt = 5; tt && jt != ref.end(); tt--) {
            auto [left_sum, left_bit] = *jt;

            int curdif = abs(left_sum + sum - alla);

            if (curdif < dif) {
                dif = curdif;
                res_bit = left_bit << middle | bit;
            }
            else if (curdif == dif) {
                res_bit = min(res_bit, left_bit << middle | bit);
            }

            ++jt;
        }

        jt = it;

        if (jt != ref.begin()) {
            for (int tt = 5; tt; tt--) {
                --jt;
                auto [left_sum, left_bit] = *jt;

                int curdif = abs(left_sum + sum - alla);

                if (curdif < dif) {
                    dif = curdif;
                    res_bit = left_bit << middle | bit;
                }
                else if (curdif == dif) {
                    res_bit = min(res_bit, left_bit << middle | bit);
                }

                if (jt == ref.begin()) {
                    break;
                }
            }
        }


    }


    assert(res_bit != -1);

    vector<int> res(n);

    for (int i = 0; i < n; i++) {
        res[n - 1 - i] = !!(res_bit & (1 << i));
    }

    for (auto i : res) {
        cout << i + 1 << ' ';
    }
    cout << '\n';


















    return 0;
}