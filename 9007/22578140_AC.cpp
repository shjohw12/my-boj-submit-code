#include <bits/stdc++.h>
#define int long long
#define zmrl(x) (int)((x).size())
#define ahen(x) (x).begin(), (x).end()
#define pb push_back
#define fi first
#define se second
using namespace std;
using pii = pair<int, int>;

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int TC; cin>>TC;
    for (int tc=1; tc<=TC; tc++) {
        int k, n; cin>>k>>n;
        int A[4][1010];
        for (int i=0; i<4; i++) {
            for (int j=1; j<=n; j++) cin>>A[i][j];
        }
        vector<int> sum1, sum2;
        for (int i=1; i<=n; i++) {
            for (int j=1; j<=n; j++) sum1.pb(A[0][i] + A[1][j]);
        }
        for (int i=1; i<=n; i++) {
            for (int j=1; j<=n; j++) sum2.pb(A[2][i] + A[3][j]);
        }
        sort(ahen(sum1));
        sum1.erase(unique(ahen(sum1)), sum1.end());
        sort(ahen(sum2));
        sum2.erase(unique(ahen(sum2)), sum2.end());
        int res = sum1[0] + sum2[0];
        for (auto &cur : sum1) {
            auto it = upper_bound(ahen(sum2), k-cur);
            if (it != sum2.begin()) {
                int tmp = *(it-1) + cur;
                if (abs(k-tmp) < abs(k-res)) {
                    res = tmp;
                }
                else if (abs(k-tmp) == abs(k-res) && tmp < res) {
                    res = tmp;
                }
            }
            if (it != sum2.end()) {
                int tmp = *it + cur;
                if (abs(k-tmp) < abs(k-res)) {
                    res = tmp;
                }
                else if (abs(k-tmp) == abs(k-res) && tmp < res) {
                    res = tmp;
                }
            }
        }
        cout << res << '\n';
    }
    return 0;
}