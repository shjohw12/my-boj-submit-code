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


    int TC; cin >> TC;
    while (TC--) {
        int n; cin >> n;
        n %= 28;
        if (n == 0) n = 28;
        if (n >= 16) n = 30 - n;
        for (int i = 3; i >= 0; i--) {
            if (n & (1 << i)) {
                cout << "딸기";
            }
            else cout << "V";
        }
        cout << '\n';
    }


    return 0;
}