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

    int n; cin >> n;
    list<int> A;
    for (int i = 1; i <= n; i++) {
        int a; cin >> a; A.push_back(a);
    }

    int s; cin >> s;

    vector<int> res;

    while (sz(A) && s) {
        auto it = A.begin();
        int idx = 1;
        int x = 0;
        int mx = *it;
        ++it;

        while (it != A.end() && idx <= s) {
            if (*it > mx) {
                mx = *it;
                x = idx;
            }
            ++it;
            ++idx;
        }

        res.push_back(mx);
        it = A.begin();
        advance(it, x);
        A.erase(it);
        s -= x;
    }

    while (sz(A)) {
        res.push_back(*A.begin());
        A.erase(A.begin());
    }

    for (auto i : res) cout << i << ' ';
    cout << '\n';

    return 0;
}