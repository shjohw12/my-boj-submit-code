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
    // ios::sync_with_stdio(0); cin.tie(0);

    int TC; cin >> TC;
    while (TC--) {
        string s; cin >> s;
        int n; cin >> n >> ws;
        deque<int> A(n);
        getchar();
        for (int i = 0; i < n; i++) {
            if (i == 0) scanf("%lld", &A[i]);
            else scanf(",%lld", &A[i]);
        }
        getchar();

        bool rev = 0;
        bool ok = 1;
        for (auto i : s) {
            if (i == 'R') rev ^= 1;
            else {
                if (sz(A) == 0) {
                    ok = 0;
                    break;
                }
                if (rev) A.pop_back();
                else A.pop_front();
            }
        }

        if (ok == 0) cout << "error" << '\n';
        else {
            if (rev) reverse(all(A));
            cout << '[';
            for (int i = 0; i < sz(A); i++) {
                if (i == 0) printf("%lld", A[i]);
                else printf(",%lld", A[i]);
            }
            cout << ']' << '\n';
        }
    }

    return 0;
}