#include <bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(), (x).end()
using namespace std;
using ll = long long;
constexpr int INF = 0x3f3f3f3f3f3f3f3f;
constexpr int MINF = 0xc0c0c0c0c0c0c0c0;

void Main(int testCase) {
    //
    int n, p, k, d;
    cin >> n >> p >> k >> d;

    // 0, 0, .. 0, 1, 2, .. d - 1
    // 1부터 d-1 까지의 합

    // d(d-1)/2

    int sum = d * (d - 1) / 2;

    if (sum > p) {
        cout << "Wrong information" << '\n';
        return;
    }
    int left = p - sum;

    if (d == 1) {
        if (n == k) {
            if (p % n != 0) {
                cout << "Wrong information" << '\n';
                return;
            }
            for (int i = 0; i < n; i++) {
                cout << p / n << '\n';
            }
            return;
        }

        for (int t = 0; t <= p; t++) {
            // 상위 k명 점수가 t
            if (k * t > p) {
                break;
            }

            int na = n - k;

            int naa = p - k * t;

            int nmax = (naa + na - 1) / na;

            if (nmax > t) {
                continue;
            }

            int r = naa % na;

            for (int i = 0; i < k; i++) {
                cout << t << '\n';
            }
            for (int i = k, j = 0; i < n; i++, j++) {
                if (j < r) {
                    cout << naa / na + 1 << '\n';
                } else {
                    cout << naa / na << '\n';
                }
            }

            return;
        }

        cout << "Wrong information" << '\n';
        return;
    }

    for (int i = 0; i < n; i++) {
        if (i == 0) {
            cout << d - 1 + left << '\n';
        } else if (i < d - 1) {
            cout << d - 1 - i << '\n';
        } else {
            cout << 0 << '\n';
        }
    }
}

signed main() {
#ifdef LOCAL
    freopen("output.txt", "w", stdout);
    freopen("debug.txt", "w", stderr);
#endif
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout << fixed << setprecision(20);

    int TestCase = 1;
    // cin >> TestCase;

    for (int testCase = 0; testCase < TestCase; testCase++) {
        Main(testCase);
    }

    return 0;
}