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
    ios::sync_with_stdio(0);
    cin.tie(0);


    int n, k; cin >> n >> k;
    vector<int> a(n);
    for (auto &i : a) {
        cin >> i;
    }

    vector<int> cnt(k + 5);
    for (auto i : a) {
        ++cnt[i];
    }

    int res = inf;

    for (int i = 0; i < n; i++) {
        vector<int> ccnt(k + 5);

        int x = 0;

        for (int j = i; j < n; j++) {
            if (ccnt[a[j]] == 0) {
                ++x;
            }
            ++ccnt[a[j]];
            if (ccnt[a[j]] == cnt[a[j]]) {
                --x;
            }
            if (x == k) {
                res = min(res, j - i + 1);
            }
        }
    }

    if (res == inf) {
        res = 0;
    }

    cout << res << '\n';









    return 0;
}