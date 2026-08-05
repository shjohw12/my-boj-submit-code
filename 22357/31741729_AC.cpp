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

    int K, n; cin >> K >> n;

    for (int i = 2000; K; i++) {
        int x = i;
        bool ok = 1;
        for (int j = 2; j * j <= x; j++) {
            if (x % j == 0) {
                ok = 0;
                break;
            }
        }
        if (ok) {
            int lim = n;
            for (int j = 1; lim; j += i, lim--) {
                cout << j << ' ';
            }
            cout << '\n';
            --K;
        }
    }


    return 0;
}