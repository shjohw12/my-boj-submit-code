#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;




void solve(int n, int K, int from, int to) {
    assert(K > 0);

    int j = -1;

    int mid = 6 - from - to;

    int bot, upbot;

    for (int i = n - 1, sw = 0; i >= 0; i--, sw ^= 1) {
        if (sw == 0) {
            bot = to;
            upbot = mid;
        }
        else {
            bot = mid;
            upbot = to;
        }
        if ((1LL << i) - 1 < K) {
            j = i;
            break;
        }
    }

    K -= (1LL << j) - 1;

    if (K == 1) {
        cout << from << ' ' << bot << '\n';
        return;
    }

    K -= 1;

    solve(j, K, upbot, bot);
}



signed main() {
    ios::sync_with_stdio(0); cin.tie(0);



    int n, K; cin >> n >> K;

    solve(n, K, 1, 3);





    return 0;
}