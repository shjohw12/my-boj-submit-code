#include<bits/stdc++.h>
using namespace std;

const int dx[] = { -2, 0, 0, 2 };
const int dy[] = { 0, -2, 2, 0 };

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    int N, K; cin >> N >> K;

    set<long long> se;

    vector<pair<int, int>> xy(K);

    set<long long> o;

    for (int i = 0; i < K; i++) {
        cin >> xy[i].first >> xy[i].second;
        o.insert((long long)(xy[i].first - 1) * N + (xy[i].second - 1));
    }

    for (int i = 0; i < K; i++) {
        auto [x, y] = xy[i];

        for (int d = 0; d < 4; d++) {
            int nx = x + dx[d];
            int ny = y + dy[d];
            if (nx >= 1 && nx <= N && ny >= 1 && ny <= N) {
                --nx, --ny;
                long long v = (long long)(nx)*N + ny;
                if (o.count(v) == 0) {
                    se.insert(v);
                }
            }
        }
    }

    cout << se.size() << '\n';

    return 0;
}