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
    int N, K, A, B;
    cin >> N >> K >> A >> B;

    vector<int> plants(N, K);

    int last = -1;

    int day = 1;

    while (1) {
        last += 1;
        last %= N;

        for (int i = last; i < last + A; i++) {
            plants[i] += B;
        }

        last += A - 1;

        for (int i = 0; i < plants.size(); i++) {
            plants[i] -= 1;
        }

        if (count(all(plants), 0) > 0) {
            break;
        }

        ++day;
    }

    cout << day << '\n';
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