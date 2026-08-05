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



    int n; cin >> n;
    vector<int> A(n + 5), B(n + 5), C(n + 5);

    for (int i = 1; i <= n; i++) {
        int a; cin >> a;
        A[a] = i;
    }

    for (int i = 1; i <= n; i++) {
        int a; cin >> a;
        B[a] = i;
    }

    for (int i = 1; i <= n; i++) {
        int a; cin >> a;
        C[a] = i;
    }

    vector<pi> v;
    for (int i = 1; i <= n; i++) {
        v.push_back(pi(C[i], i));
    }

    sort(all(v));

    set<pi> se;

    int res = 0;

    for (auto [_, x] : v) {
        auto it = se.lower_bound(pi(A[x], 0));
        if (it == se.begin() || prev(it)->second > B[x]) {
            ++res;
            se.insert(pi(A[x], B[x]));
            it = se.lower_bound(pi(A[x], inf));

            while (it != se.end()) {
                if (it->second > B[x]) {
                    it = se.erase(it);
                }
                else {
                    break;
                }
            }
        }
        else {
            --it;
            if (it->second > B[x]) {
                se.insert(pi(A[x], B[x]));
            }
        }
    }

    cout << res << '\n';








    return 0;
}