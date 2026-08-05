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




    int n, K; cin >> n >> K;
    string s; cin >> s;
    int h = count(all(s), 'H');

    int res = -1;

    for (int i = 0; i <= n * n; i++) {
        if (K * i < h) {
            continue;
        }
        if ((K * i - h) % 2 == 0) {
            res = i;
            break;
        }
    }

    cout << res << '\n';





    return 0;
}