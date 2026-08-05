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

    int ascore = accumulate(all(a), 0LL);
    for (int i = 0; i < n; i++) {
        cin >> b[i];
        a[i] += b[i];
    }

    int bscore = accumulate(all(b), 0LL);


    int sz = n / 2;

    int dif = inf;
    int res_bit = -1;

    for (int bit = 0; bit < 1 << sz; bit++) {
        int sum = 0;
        for (int i = 0; i < sz; i++) {
            if (bit & (1 << i)) {
                sum += a[sz - 1 - i];
            }
        }

        auto &ref = dp[__builtin_popcount(bit)];

        auto it = ref.find(sum);


        if (it == ref.end()) {
            ref[sum] = bit;
        }
        // debug(__builtin_popcount(bit), bit, sum);
    }


    int all = ascore + bscore + accumulate(all(a), 0LL);

    // debug(all);

    for (int bit = 0; bit < 1 << sz; bit++) {
        int sum = 0;
        for (int i = 0; i < sz; i++) {
            if (bit & (1 << i)) {
                sum += a[n - 1 - i];
            }
        }

        auto &ref = dp[sz - __builtin_popcount(bit)];

        // debug(sz(ref));

        auto it = ref.lower_bound(all / 2 - (bscore + sum));

        auto jt = it;

        for (int tt = 5; tt && jt != ref.end(); tt--) {
            auto [left_score, left_bit] = *jt;

            int myscore = left_score + bscore + sum;
            int yourscore = all - myscore;

            int curdif = abs(myscore - yourscore);

            if (curdif < dif) {
                dif = curdif;
                res_bit = left_bit << sz | bit;
            }
            else if (curdif == dif) {
                res_bit = min(res_bit, left_bit << sz | bit);
            }

            ++jt;
        }

        jt = it;

        if (jt != ref.begin()) {
            for (int tt = 5; tt; tt--) {
                --jt;
                auto [left_score, left_bit] = *jt;

                int myscore = left_score + bscore + sum;
                int yourscore = all - myscore;

                int curdif = abs(myscore - yourscore);

                if (curdif < dif) {
                    dif = curdif;
                    res_bit = left_bit << sz | bit;
                }
                else if (curdif == dif) {
                    res_bit = min(res_bit, left_bit << sz | bit);
                }

                if (jt == ref.begin()) {
                    break;
                }
            }
        }



    }


    assert(res_bit != -1);

    vector<int> res;

    for (int i = 0; i < n; i++) {
        res.push_back(!!(res_bit & (1 << i)));
    }

    reverse(all(res));

    for (auto i : res) {
        cout << i + 1 << ' ';
    }
    cout << '\n';


















    return 0;
}