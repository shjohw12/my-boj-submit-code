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
    vector<pii> g;
    int m = accumulate(A+1, A+n+1, 1LL, multiplies<int>());
    int res = 1;
    if (m > 1 && m % 2 == 0) {
        int cnt = 0;
        while (m > 1 && m % 2 == 0) {
            m /= 2;
            cnt++;
        }
        cnt /= n;
        if (cnt >= 1) {
            g.pb({2, cnt});
            while (cnt--) res *= 2;
        }
    }
    vector<int> mindiv(N, 0);
    for (int i=2; i<N; i+=2) mindiv[i] = 2;
    for (int i=3; i<N; i+=2) {
        if (mindiv[i]) continue;
        mindiv[i] = i;
        int cnt = 0;
        while (m > 1 && m % i == 0) {
            m /= i;
            cnt++;
        }
        cnt /= n;
        if (cnt >= 1) {
            g.pb({i, cnt});
            while (cnt--) res *= i;
        }
        for (int j=i*i; j<N; j+=i*2) mindiv[j] = i;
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