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


    int n, C; cin >> n >> C;
    multiset<int> AA;
    for (int i = 0; i < n; i++) {
        int a; cin >> a; AA.insert(a);
    }

    int here = -1;
    for (int le = 1, ri = n; le <= ri;) {
        int mid = (le + ri) / 2;
        int cur = mid;
        auto A = AA;
        while (sz(A)) {
            if (sz(A) == 1) {
                --cur;
                break;
            }
            auto it = A.begin();
            auto jt = A.upper_bound(C - *it);
            if (jt == A.begin()) {
                A.erase(it);
                --cur;
            }
            else {
                --jt;
                if (it == jt) {
                    if (jt == A.begin()) {
                        A.erase(it);
                        --cur;
                    }
                    else {
                        A.erase(it);
                        A.erase(jt);
                        --cur;
                    }
                }
                else {
                    A.erase(it);
                    A.erase(jt);
                    --cur;
                }
            }
        }
        if (cur >= 0) {
            here = mid;
            ri = mid - 1;
        }
        else {
            le = mid + 1;
        }
    }

    assert(~here);
    cout << here << '\n';

    return 0;
}