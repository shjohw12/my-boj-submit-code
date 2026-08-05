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
    vector<int> mindiv(N, 0);
    for (int i=2; i<N; i+=2) mindiv[i] = 2;
    for (int i=3; i<N; i+=2) {
        if (mindiv[i]) continue;
        mindiv[i] = i;
        for (int j=i*i; j<N; j+=i*2) mindiv[j] = i;
    }
    int n; cin>>n;
    int A[105];
    for (int i=1; i<=n; i++) cin>>A[i];
    int m = accumulate(A+1, A+n+1, 1LL, multiplies<int>());
    vector<pii> g;
    int res = 1;
    while (m > 1) {
        int d = mindiv[m];
        int cnt = 0;
        while (m % d == 0) {
            m /= d;
            cnt++;
        }
        cnt /= n;
        if (cnt >= 1) {
            g.pb({d, cnt});
            while (cnt--) res *= d;
        }
    }
    int rescnt = 0;
    for (int i=1; i<=n; i++) {
        int tmp = A[i];
        for (auto &cur : g) {
            int cnt = 0;
            while (tmp % cur.fi == 0) {
                tmp /= cur.fi;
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