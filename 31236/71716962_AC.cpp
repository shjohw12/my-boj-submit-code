#include<bits/stdc++.h>

using namespace std;

pair<long long, long long> operator-(pair<long long, long long> a, pair<long long, long long> b) {
    return {a.first - b.first, a.second - b.second};
}

long long operator*(pair<long long, long long> a, pair<long long, long long> b) {
    return a.first * b.second - a.second * b.first;
}

int ccw(pair<long long, long long> a, pair<long long, long long> b, pair<long long, long long> c) {
    long long d = (b - a) * (c - a);
    return d < 0 ? -1 : d > 0;
}

void Main(int testCase) {
    int N;
    cin >> N;
    vector<pair<long long, long long>> points(N);
    for (auto &[x, y]: points) {
        cin >> x >> y;
    }

    vector<int> far(N);

    int res = -1;

    for (int i = 0; i + 2 < N; i++) {
        far[i] = i == 0 ? 1 : max(far[i - 1], i + 1);
        while (far[i] + 1 < N
               && ccw(points[far[i] - 1], points[far[i]], points[far[i] + 1]) == 1
               && ccw(points[far[i]], points[far[i] + 1], points[i]) == 1
               && ccw(points[far[i] + 1], points[i], points[i + 1]) == 1) {
            ++far[i];
        }

        if (far[i] - i + 1 >= 3) {
            res = max(res, far[i] - i + 1);
        }
    }

    cout << res << '\n';
}

int main() {
#ifdef LOCAL
    freopen("input.txt", "r", stdin);
#endif

    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout << fixed << setprecision(20);

    int TestCase = 1;
//    cin >> TestCase;
    for (int testCase = 0; testCase < TestCase; testCase++) {
        Main(testCase);
    }

    return 0;
}