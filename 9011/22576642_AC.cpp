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
        int n; cin>>n;
        int R[105];
        for (int i=1; i<=n; i++) cin>>R[i];
        int res[105];
        set<int> s;
        bool flag = true;
        for (int i=n; i>=1; i--) {
            int cur = R[i];
            for (int j=1;; j++) {
                if (s.count(j)) continue;
                if (cur == 0) {
                    if (j > n || s.count(j)) {
                        flag = false;
                    }
                    else {
                        s.insert(res[i] = j);
                    }
                    break;
                }
                else cur--;
            }
            if (!flag) break;
        }
        if (!flag) {
            cout << "IMPOSSIBLE\n";
            continue;
        }
        for (int i=1; i<=n; i++) cout << res[i] << ' ';
        cout << '\n';
    }
    return 0;
}