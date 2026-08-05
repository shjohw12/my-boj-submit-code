#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
#define pb push_back
#define x first
#define y second
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

pi A[1010];
vector<pi> X[10010];
vector<pi> Y[10010];

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n; cin>>n;
    for (int i=1; i<=n; i++) {
        cin>>A[i].x>>A[i].y;
        X[A[i].x].pb(pi(A[i].y, i));
        Y[A[i].y].pb(pi(A[i].x, i));
    }
    using ti = tuple<int,int,int>;
    vector<ti> verti;
    vector<ti> hori;
    for (int i=0; i<=10000; i++) {
        assert(sz(X[i])%2==0);
        sort(all(X[i]));
        for (int j=0; j<sz(X[i]); j+=2) {
            verti.pb(ti(i, X[i][j].y, X[i][j+1].y));
        }
        assert(sz(Y[i])%2==0);
        sort(all(Y[i]));
        for (int j=0; j<sz(Y[i]); j+=2) {
            hori.pb(ti(i, Y[i][j].y, Y[i][j+1].y));
        }
    }

    sort(all(verti));
    sort(all(hori));

    int res = 0;

    for (int i=0; i<sz(verti); i++) {

        auto [L, d, u] = verti[i];
        assert(A[d].y < A[u].y);
        set<int> se;
        for (int j=0; j<=10000; j++) se.insert(j);

        for (int j=i+1; j<sz(verti); j++) {

            auto [R, dd, uu] = verti[j];
            assert(A[dd].y < A[uu].y);
            if (L == R) continue;

            pi hi = min(pi(A[u].y, u), pi(A[uu].y, uu));
            pi lo = max(pi(A[d].y, d), pi(A[dd].y, dd));


            int high = hi.x, low = lo.x;


            if (low >= high) {
                auto it = se.lower_bound(A[dd].y);
                while (it != se.end() && *it <= A[uu].y) it = se.erase(it);
                continue;
            }


            int lower = -1, upper = -1;

            auto iit = lower_bound(all(hori), ti(low, 0, 0));

            while (iit != hori.end()) {
                auto [y, i1, i2] = *iit;
                if (y > high) break;

                if (lower==-1) {
                    if (min(A[i1].x, A[i2].x) <= L && max(A[i1].x, A[i2].x) >= R) {
                        lower = y;
                    }
                }
                else {
                    if (y != lower) {
                        if (min(A[i1].x, A[i2].x) <= L && max(A[i1].x, A[i2].x) >= R) {
                            upper = y;
                            break;
                        }
                        if (!(max(A[i1].x, A[i2].x) <= L || min(A[i1].x, A[i2].x) >= R)) {
                            break;
                        }
                    }
                }
                ++iit;
            }

            if (upper == -1) {
                auto it = se.lower_bound(A[dd].y);
                while (it != se.end() && *it <= A[uu].y) it = se.erase(it);
                continue;
            }

            auto it = se.upper_bound(lower);
            int cur = lower + 1;
            while (it != se.end() && *it < upper) {
                if (*it != cur) break;
                ++it;
                ++cur;
            }

            // if (i==4 && j==5) printf("hi %lld %lld %lld\n", lower, upper, cur);

            if (cur == upper) {
                // printf("%lld %lld\n", i, j);
                ++res;
            }



            it = se.lower_bound(A[dd].y);
            while (it != se.end() && *it <= A[uu].y) it = se.erase(it);

        }
    }
    cout<<res<<'\n';
    return 0;
}