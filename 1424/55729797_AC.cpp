#include <bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(), (x).end()
using namespace std;
using ll = long long;
constexpr int INF = 0x3f3f3f3f3f3f3f3f;
constexpr int MINF = 0xc0c0c0c0c0c0c0c0;

void Main(int testCase) {
    int n, len, capa;
    cin >> n >> len >> capa;

    // num = 한 씨디에 넣을 수 있는 노래 개수
    int num = (capa + 1) / (len + 1);

    if (num % 13 == 0) {
        --num;
    }

    int res = (n + num - 1) / num;
    int r = n % num;
    if (r != 0 && r % 13 == 0) {
        if (res == 1) {
            ++res;
        } else if (num % 13 == 1) {
            if ((r + 2) * len + (r + 1) > capa) {
                ++res;
            }
        }
    }

    cout << res << '\n';
}

signed main() {
#ifdef LOCAL
    freopen("input.txt", "r", stdin);
    freopen("output.txt", "w", stdout);
#endif
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout << fixed << setprecision(20);

    int TC = 1;
    for (int tc = 0; tc < TC; tc++) {
        Main(tc);
    }

    return 0;
}