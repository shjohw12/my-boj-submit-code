#include<bits/stdc++.h>

using namespace std;

int main() {
#ifdef LOCAL
    freopen("input.txt", "r", stdin);
#endif

    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;
    vector<vector<int>> a(n, vector<int>(m));
    vector<vector<int>> b(n, vector<int>(m));

    auto get = [](vector<vector<int>> &grid) {
        for (auto &ro: grid) {
            for (auto &co: ro) {
                cin >> co;
            }
        }
    };

    get(a);
    get(b);

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            a[i][j] += b[i][j];
        }
    }

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            cout << a[i][j] << ' ';
        }
        cout << '\n';
    }


    return 0;
}