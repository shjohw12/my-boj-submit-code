#include<bits/stdc++.h>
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
    int s,f,m; cin>>s>>f>>m;
    int res = 1;
    for (int i=2; i<=m; i++) {
        int cur = i;
        bool flag = true;

        for (int j=2; j*j<=cur && flag; j++) {
            if (cur % j) continue;
            int cnt = 0;
            while (cur % j == 0) {
                cur /= j;
                cnt++;
            }

            for (int k=j;; k*=j) {
                int ccnt = (s+f)/k - (s+k)/k + 1;
                if (ccnt <= 0) break;
                if (cnt-=ccnt <= 0) break;
            }

            if (cnt > 0) flag = false;

        }

        if (flag && cur > 1) {
            if ((s+f)/cur - (s+cur)/cur < 0) flag = false;
        }

        if (flag) res = i;

    }
    cout << res << '\n';
    return 0;
}