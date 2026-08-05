#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;




const int mod = int(1e9) + 7;


signed main() {
    ios::sync_with_stdio(0); cin.tie(0);




    int n; cin >> n;
    vector<int> a(n);
    for (auto &i : a) {
        cin >> i;
    }

    sort(all(a));

    int pf = 0;
    int sf = accumulate(all(a), 0LL);

    int res = 0;

    for (int i = 0; i < n;) {
        int j = i;
        while (j < n && a[j] == a[i]) {
            ++j;
        }

        int cur = 0;

        for (int k = i; k < j; k++) {
            cur += a[k];
            sf -= a[k];
        }

        res += pf * cur % mod * sf % mod;
        if (res >= mod) {
            res -= mod;
        }

        for (int k = i; k < j; k++) {
            pf += a[k];
        }

        i = j;
    }

    cout << res << '\n';


    return 0;
}