#include <bits/stdc++.h>
#define int long long
#define zmrl(x) (int)((x).size())
#define ahen(x) (x).begin(), (x).end()
#define pb push_back
#define fi first
#define se second
using namespace std;
using pii = pair<int, int>;
const int N = 1e6+5;

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n; cin>>n;
    int A[105];
    for (int i=1; i<=n; i++) cin>>A[i];
    vector<int> p(N, 0);
    for (int i=1; i<=n; i++) {
        int cur = A[i];
        for (int j=2; j<=sqrt(cur); j++) {
            if (cur % j == 0) {
                int cnt = 0;
                while (cur % j == 0) {
                    cur /= j;
                    cnt++;
                }
                p[j] += cnt;
            }
        }
        if (cur > 1) p[cur] += 1;
    }
    int res = 1;
    vector<pii> g;
    for (int i=2; i<N; i++) {
        if (p[i] >= n) {
            int cnt = p[i] / n;
            g.pb({i, cnt});
            while (cnt--) res *= i;
        }
    }
    int rescnt = 0;
    for (int i=1; i<=n; i++) {
        for (auto &cur : g) {
            int cnt = 0;
            while (A[i] % cur.fi == 0) {
                A[i] /= cur.fi;
                cnt++;
            }
            if (cnt < cur.se) {
                rescnt += cur.se-cnt;
            }
        }
    }
    cout << res << ' ' << rescnt << '\n';
    return 0;
}