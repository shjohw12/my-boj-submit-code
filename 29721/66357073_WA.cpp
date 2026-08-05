#include<bits/stdc++.h>
using namespace std;

const int dx[] = { -2, 0, 0, 2 };
const int dy[] = { 0, -2, 2, 0 };

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    int N, K; cin >> N >> K;

    set<long long> se;

    for (int i = 0; i < K; i++) {
        int x, y; cin >> x >> y;

        for (int d = 0; d < 4; d++) {
            int nx = x + dx[d];
            int ny = y + dy[d];
            if (nx >= 1 && nx <= N && ny >= 1 && ny <= N) {
                --nx, --ny;
                se.insert((long long)(nx)*N + ny);
            }
        }
    }

    cout << se.size() << '\n';

    return 0;
}