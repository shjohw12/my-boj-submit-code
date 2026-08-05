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
    vector<double> a(n);
    for (auto &i : a) {
        cin >> i;
    }

    double res = a[0];
    double dp = a[0];
    for (int i = 1; i < n; i++) {
        if (dp > 1) {
            dp = dp * a[i];
        }
        else {
            dp = a[i];
        }
        res = max(res, dp);
    }


    cout << fixed << setprecision(3) << res << '\n';







    return 0;
}